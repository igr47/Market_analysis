#ifndef MARKETDATA_H
#define MARKETDATA_H

#include <string>
#include <vector>
#include <chrono>

//Market open,high,close,low,close,volume per trade perid Timestamp
struct PriceData {
	std::string timestamp;
	double open;
	double high;
	double low;
	double close;
	long long volume;

	PriceData(const std::string& ts = "", double o = 0.0,double h = 0.0, double l = 0.0, double c = 0.0, long long v = 0) : timestamp(ts), open(o), high(h), low(l), close(c), volume(v) {}

};

//Class declaration to simulate market behavoirs b generating values like market movements
class MarketDataGenerator {
	private:
		double currentPrice;
		double volatility;
		double trend;
		long long baseVolume;
		
	public:
		MarketDataGenerator(double startPrice = 100.00, double vol = 0.02, double tr = 0.001, long long baseVol = 1000000) ;
		PriceData generateNextPrice();
		std::vector<PriceData> generateSeries(int numPoints);

		//Getters for analysis
		double getCurrentPrice() const { return currentPrice; }
		double getVolatility() const { return volatility; }
		double getTrend() const { return trend; }
};

#endif
