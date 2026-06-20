#include "AmericanPutOption.h"
#include "AmericanOption.h"
#include "Option.h"

AmericanPutOption::AmericanPutOption(double a, double b) : AmericanOption(a, b) {}

double AmericanPutOption::payoff(double z) const {
	return std::max(getStrike() - z, 0.0);
}

OptionType AmericanPutOption::getOptionType() const {
	return _type;
}