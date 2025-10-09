#ifndef MARKETANALYZER_H
#define MARKETANALYZER_H

#include "indicators.h"
#include <vector>
#include <memory>
#include <map>

class MarketAnalyzer {
	private:
		std::vector<std::unique_ptr<BaseIndicator>> indicators;
		std::vector<PriceData> marketData;

	public:
		MarketAnalyzer();
		 
		void addIndicator(std::unique_ptr<BaseIndicator> indicator);
		void processData(const PriceData& data);
		void processDataSeries(const std::vector<PriceData>& dataSeries);

		void displayCurrentState() const;
		void displayHistoricalCorelations() const;
		void displaySummaryStatistics() const;

		const std::vector<PriceData>& getMarketData() const { return  marketData; }
		const BaseIndicator* getIndicator(const std::string& name) const;

}; 

#endif
