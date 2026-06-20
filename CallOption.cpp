#include "CallOption.h"
#include "EuropeanVanillaOption.h"
#include "Option.h"

CallOption::CallOption(double a, double b) : EuropeanVanillaOption(a, b) {}

double CallOption::payoff(double z) const {
	return std::max(0.0, z - _strike);
}


OptionType CallOption::getOptionType() const {
	return _type;
}