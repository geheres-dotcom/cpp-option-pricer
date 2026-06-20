#include "AmericanCallOption.h"
#include "AmericanOption.h"
#include "Option.h"

AmericanCallOption::AmericanCallOption(double a, double b) : AmericanOption(a, b) {}

double AmericanCallOption::payoff(double z) const {
	return std::max(z - getStrike(), 0.0);
}

OptionType AmericanCallOption::getOptionType() const {
	return _type;
}