#include "marketanalyzer.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <cmath>

MarketAnalyzer::MarketAnalyzer() {
	//We intialize with the core indicators
	indicators.push_back(std::make_unique<IntradayVolatility>(20));
	indicators.push_back(std::make_unique<TrueRange>());
	indicators.push_back(std::make_unique<AverageTrueRange>(14));
	indicators.push_back(std::make_unique<VWAP>());
	indicators.push_back(std::make_unique<Momentum>(10));
}

void MarketAnalyzer::addIndicator(std::unique_ptr<BaseIndicator> indicator) {
	indicators.push_back(std::move(indicator));
}

void MarketAnalyzer::processData(const PriceData& data) {
	marketData.push_back(data);

	for (const auto& indicator : indicators) {
		indicator->update(data);
	}
}

void MarketAnalyzer::processDataSeries(const std::vector<PriceData>& dataSeries) {
	for (const auto& data : dataSeries) {
		processData(data);
	}
}

void MarketAnalyzer::displayCurrentState() const {
	std::cout << "\n==== CURRENT MARKET ANALYSIS ====" << std::endl;

	if (!marketData.empty()) {
		const auto& latest = marketData.back();
		std::cout << "Latest Price: " << latest.timestamp
			<< " | O:" << std::fixed << std::setprecision(2) << latest.open
			<< " H:" << latest.high
			<< " L:" << latest.low
			<< " C:" << latest.close
			<< " V:" << latest.volume << std::endl;
	}

	std::cout << "\n--- INDICATORS ---" << std::endl;
	for (const auto& indicator : indicators) {
		std::cout << std::setw(20) << std::left << indicator->getName() << ": " <<std::fixed << std::setprecision(4) << indicator->getValue() << std::endl;
	}
}

void MarketAnalyzer::displayHistoricalCorelations() const{
	std::cout << "\n=== HISTORICAL RELATIONSHIPS===" << std::endl;
	
	// Extract VWAP and Momentum values for correlation analysis
	const VWAP* vwap = dynamic_cast<const VWAP*>(getIndicator("VWAP"));
	const Momentum* momentum = dynamic_cast<const Momentum*>(getIndicator("Momentum"));

	if (vwap && momentum && marketData.size() > 10) {
		const auto& vwapValues = vwap->getVWAPvalues();
		const auto& momentumValues = momentum->getMomentumValues();

		//Calculate price-VWAP relationship
		double totalAboveVWAP = 0.0;
		int count = std::min(marketData.size(), vwapValues.size());

		for (int i = 0; i < count; ++i) {
			if (marketData[i].close > vwapValues[i]) {
				totalAboveVWAP++;
			}
		}

		double percentAboveVwap = (totalAboveVWAP / count) * 100.0;
		std::cout << "Price spent " << std::fixed << std::setprecision(1) << percentAboveVwap << "%  of time abone VWAP" << std::endl;

		//Analyze momentum trends
		if (momentumValues.size() > 5) {
			double recentMomentum = momentumValues.back();
			double avgMomentum = std::accumulate(momentumValues.begin(),momentumValues.end(),0.0) / momentumValues.size();

			std::cout << "Current Momentum: " << std::fixed << std::setprecision(4) << recentMomentum << "| Average: " << avgMomentum << std::endl;

			if (recentMomentum > avgMomentum * 1.5) {
				std::cout << "-> Momentum is STRONGET than average" << std::endl;
			} else if (recentMomentum < avgMomentum * 0.5) {
				std::cout << "Momentum is WEAKER than average" << std::endl;
			}
		}
	}
}

void MarketAnalyzer::displaySummaryStatistics() const {
	if (marketData.size() < 2) return;

	std::cout << "===SUMMARY STATISTICS ===" << std::endl;

	// Price statistics
	std::vector<double> closes;
	for (const auto& data : marketData) {
		closes.push_back(data.close);
	}

	double maxPrice = *std::max_element(closes.begin(),closes.end());
	double minPrice = *std::min_element(closes.begin(),closes.end());
	double avgPrice = std::accumulate(closes.begin(),closes.end(),0.0) / closes.size();

	std::cout << "Price Range: " << std::fixed << std::setprecision(4) << minPrice << " - " <<maxPrice << " | Average: " <<avgPrice << std::endl;

	//Volatility analysis
	const AverageTrueRange* atr = dynamic_cast<const AverageTrueRange*>(getIndicator("AverageTrueRange"));
	if (atr) {
		double currentATR = atr->getValue();
		double atrPercent = (currentATR / avgPrice) * 100.0;
		std::cout << "Current ATR: " << std::fixed << std::setprecision(4) << currentATR << " (" << std::setprecision(2) << atrPercent << "% of price)" << std::endl;
	}
}

const BaseIndicator* MarketAnalyzer::getIndicator(const std::string& name) const {
	for (const auto& indicator : indicators) {
		if (indicator->getName() == name) {
			return indicator.get();
		}
	}
	return nullptr;
}

