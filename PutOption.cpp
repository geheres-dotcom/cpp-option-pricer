#include "PutOption.h"
#include "EuropeanVanillaOption.h"
#include "Option.h"

PutOption::PutOption(double a, double b) : EuropeanVanillaOption(a, b) {}

double PutOption::payoff(double z) const {
	return std::max(0.0, _strike - z);
}

OptionType PutOption::getOptionType() const {
	return _type;
}
