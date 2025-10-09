#include "marketdata.h"
#include <random>
#include <iostream> 
#include <iomanip>
#include <sstream>

MarketDataGenerator::MarketDataGenerator(double startPrice, double vol, double tr, long long baseVol) : currentPrice(startPrice), volatility(vol), trend(tr), baseVolume(baseVol) {}

PriceData MarketDataGenerator::generateNextPrice() {
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::normal_distribution<> priceChange(0.0,volatility);
	static std::uniform_real_distribution<> volumnVariation(0.5, 2.0);

	//WE generate price movements with trend
	double change = priceChange(gen) + trend;
	double newPrice = currentPrice * (1.0 + change);

	//Ensure price doesn't go negative
	if(newPrice <= 0) newPrice = currentPrice * 1.01;

	//Generate O/H/C/L data with realistic relationships
	double open = currentPrice;
	double close = newPrice;

	//High and low should bracket the open and close
	double range = newPrice * volatility;
	std::uniform_real_distribution<> highLowRange(0.0, range);

	double high = std::max(open,close) + highLowRange(gen);
	double low = std::max(0.0, std::min(open,close) - highLowRange(gen));

	//Volume trends to corelate with  volatility
	long long volume = static_cast<long long> (baseVolume * volumnVariation(gen) * (1.0 + std::abs(change) * 10));

	//Generate timestamps. Simplifed
	static int minuteCounter = 0;
	int hours = 9 + minuteCounter / 60;
	int minutes = minuteCounter % 60;
	minuteCounter += 5; //5 Minute counter
	
	std::stringstream timestamp;
	timestamp << std::setw(2) << std::setfill('0') << hours << ":" << std::setw(2) << std::setfill('0') << minutes;

	currentPrice = newPrice;

	return PriceData(timestamp.str(), open, high, low,close, volume);
}

std::vector<PriceData> MarketDataGenerator::generateSeries(int numPoints) {
	std::vector<PriceData> series;
	series.reserve(numPoints);

	for (int i = 0; i< numPoints; ++i) {
		series.push_back(generateNextPrice());
	}

	return series;
}

