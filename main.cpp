#include <iostream>
#include <vector>
#include <memory>
#include "marketanalyzer.h"
#include "marketdata.h"

void runComprehensiveTest() {
	std::cout << "=== MARKET ANALYSIS BASE SYSTEM ===" << std::endl;
	std::cout << "Generating Siulatedmarket data..." <<std::endl;

	//Create market data generator with specific charachteristics
	MarketDataGenerator generator(100.0,//start price
				      0.015,//Volatility (1.5%)
				      0.0005, //Slight upward trend
				      500000); //Base volumn
	//Generate intra day data (78 points = 6.5 hours of 5 - min data)
	auto marketData = generator.generateSeries(78);

	//Create analyser and process data
	MarketAnalyzer analyzer;

	analyzer.processDataSeries(marketData);

	//Display results
	analyzer.displayCurrentState();
	analyzer.displayHistoricalCorelations();
	analyzer.displaySummaryStatistics();
}

void runStepByStepAnalysis() {
	std::cout << "\n\n=== STEP-BY-STEP ANALYSIS ===" << std::endl;
	MarketDataGenerator generator(50.0,0.02,0.001,1000000);
	MarketAnalyzer analyzer;

	std::cout << "Processing data increamentally..." << std::endl;

	for (int i = 0; i < 20; ++i) {
		auto data = generator.generateNextPrice();
		analyzer.processData(data);

		if (i % 5 == 0) {
			std::cout << "\n--- Step " << i + 1 << " ---" << std::endl;
			analyzer.displayCurrentState();
		}
	}
}

int main() {
	try {
		runComprehensiveTest();
		runStepByStepAnalysis();

	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}

	return 0;
}

