#include "indicators.h"
#include <algorithm>
#include <numeric>
#include <cmath>
#include <iostream>

//IntraDayVolatility implementation
//Simple volatility measure
//Calculated by the period HIGH - LOW
IntradayVolatility::IntradayVolatility(int period) : BaseIndicator("IntradayVolatility"), period(period) {}

void IntradayVolatility::update(const PriceData& data) {
	double currentRange = calculateCurrentRange(data);
	dailyRanges.push_back(currentRange);

	//Keep only the most recent periods
	if (dailyRanges.size() > period) {
		dailyRanges.erase(dailyRanges.begin());
	}
}

double IntradayVolatility::getValue() const{
	if (dailyRanges.empty()) return 0.0;

	double sum = std::accumulate(dailyRanges.begin(), dailyRanges.end(), 0.0);
	return sum / dailyRanges.size();
}

double IntradayVolatility::calculateCurrentRange(const PriceData& data) const {
	return (data.high - data.low) / data.close; //Normalized range
}

void IntradayVolatility::reset () {
	dailyRanges.clear();
}

//True Range implementation
//More important than intraday range and volatility measure
//Because it takes into account of price changes those are gaps between trading periods
TrueRange::TrueRange() : BaseIndicator("TrueRange"), hasPrevious(false) {}

void TrueRange::update(const PriceData& data) {
	if (!hasPrevious) {
		previous = data;
		hasPrevious = true;
		trueRanges.push_back(data.high - data.low); //First TR is just range
		return;
	}

	double tr = calculateTrueRange(data,previous);
	trueRanges.push_back(tr);
	previous = data;
}

double TrueRange::getValue() const {
	if (trueRanges.empty()) return 0.0;
	return trueRanges.back();
}

double TrueRange::calculateTrueRange(const PriceData& current,const PriceData& prev) const{
	double tr1 = current.high - current.low;
	double tr2 = std::abs(current.high - prev.close);
	double tr3 = std::abs(current.low - prev.close);

	return std::max(tr1, std::max(tr2,tr3));
}

void TrueRange::reset() {
	trueRanges.clear();
	hasPrevious = false;
}

AverageTrueRange::AverageTrueRange(int period) : BaseIndicator("AverageTrueRange"), period(period), smoothingFactor(1.0 / period) {
	trueRange = std::make_unique<TrueRange>();
}

void AverageTrueRange::update(const PriceData& data) {
	trueRange->update(data);
	double currentIR = trueRange->getValue();

	if (atrValues.empty()) {
		atrValues.push_back(currentIR);
	} else {
		//Wilders smoothing method
		double previousAtr = atrValues.back();
		double newATR = (previousAtr * (period - 1) + currentIR) / period;
		atrValues.push_back(newATR);
	}
}

double AverageTrueRange::getValue() const {
	if (atrValues.empty()) return 0.0;
	return atrValues.back();
}

void AverageTrueRange::reset() {
	trueRange->reset();
	atrValues.clear();
}

//VWAP Implementation
VWAP::VWAP() : BaseIndicator("VWAP"), cumulativeVolumePrice(0.0), cumulativeVolume(0) {}

void VWAP::update(const PriceData& data) {
	double typicalPrice = (data.high + data.low + data.close) / 3.0;
	cumulativeVolumePrice += typicalPrice * data.volume;
	cumulativeVolume += data.volume;

	double currentVWAP = (cumulativeVolume > 0) ? cumulativeVolumePrice / cumulativeVolume : 0.0;
	vwapValues.push_back(currentVWAP);
}

double VWAP::getValue() const {
	if (vwapValues.empty()) return 0.0;
	return vwapValues.back();
}

void VWAP::reset() {
	cumulativeVolumePrice = 0.0;
	cumulativeVolume = 0;
	vwapValues.clear();
}

//Momentum implementation
Momentum::Momentum(int period) : BaseIndicator("Momentum"), period(period){}

void Momentum::update(const PriceData& data) {
	priceHistory.push_back(data);

	//Keep history managable
	if (priceHistory.size() > period * 2) {
		priceHistory.erase(priceHistory.begin());
	}

	if (priceHistory.size() > period) {
		double currentPrice = data.close;
		double pastPrice = priceHistory[priceHistory.size() - period - 1].close;
		momentumValues.push_back(currentPrice - pastPrice);
	} else {
		momentumValues.push_back(0.0);
	}
}

double Momentum::getValue() const {
	if (momentumValues.empty()) return 0.0;
	return momentumValues.back();
}

void Momentum::reset() {
	priceHistory.clear();
	momentumValues.clear();
}

