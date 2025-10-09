#ifndef INDICATOR_H
#define INDICATOR_H

#include "marketdata.h"
#include <vector>
#include <memory>

class BaseIndicator {
	protected:
		std::string name;

	public:
		BaseIndicator(const std::string& indicatorName) : name(indicatorName) {}
		virtual ~BaseIndicator () = default;

		virtual void update(const PriceData& data) = 0;
		virtual double getValue() const = 0;
		virtual void reset() = 0;

		std::string getName() const { return name; }

};

//Intraday volatility(range_based) 
//Simply (HIGH-LOW)
class IntradayVolatility : public BaseIndicator {
	private:
		std::vector<double> dailyRanges;
		int period;

	public:
		IntradayVolatility(int perion = 20);
		void update(const PriceData& data) override;
		double getValue() const override;
		void reset() override;

		double calculateCurrentRange(const PriceData& data) const;
};

//True range
//More acurrate than intraday range/Volatility sice it accounts for prevoius closes
//Formula max(high - low (high - previous_close) (low - previous_close))
class TrueRange : public BaseIndicator {
	private:
		std::vector<double> trueRanges;
		PriceData previous;
		bool hasPrevious;

	public:
		TrueRange();
		void update(const PriceData& data) override;
		double getValue() const override;
		void reset() override;

		double calculateTrueRange(const PriceData& current, const PriceData& prev) const;
};

//Avearage True Range
//Calculated by the sum of the average True Ranges divided by the period
//Key and essential in volatilitymeasure and indicators
class AverageTrueRange : public BaseIndicator {
	private:
		std::unique_ptr<TrueRange> trueRange;
		std::vector<double> atrValues;
		int period;
		double smoothingFactor;

	public:
		AverageTrueRange(int period = 14);
		void update(const PriceData& data) override;
		double getValue() const override;
		void reset() override;

		const std::vector<double>& getAtrValues() const { return atrValues; }
};

//Volume Weighted Average Price
//Is the averge price of a security throughout the day weighted by volume
//Tells the true average price that traders are actually paying considering both price and volume
class VWAP : public BaseIndicator {
	private:
		double cumulativeVolumePrice;
		long long cumulativeVolume;
		std::vector<double> vwapValues;

	public:
		VWAP();
		void update(const PriceData& data) override;
		double getValue() const override;
		void reset() override;

		const std::vector<double>& getVWAPvalues() const { return vwapValues; }
};

//Momentum Indicator
//Measures the rate of price change over a specific period
//Tells How strong  trend is moving and whether it's accelerating or decelerating
class Momentum : public BaseIndicator {
	private:
		std::vector<PriceData> priceHistory;
		int period;
		std::vector<double> momentumValues;

	public:
		Momentum(int period = 10);
		void update(const PriceData& data) override;
		double getValue() const override;
		void reset() override;

		const std::vector<double>& getMomentumValues() const { return momentumValues; }
};

#endif
