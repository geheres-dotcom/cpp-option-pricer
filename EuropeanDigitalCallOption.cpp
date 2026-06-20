#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalOption.h"
#include "Option.h"

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double a, double b) : EuropeanDigitalOption(a, b) {}

double EuropeanDigitalCallOption::payoff(double z) const {
	if (z >= _strike) {
		return 1;
	}
	else {
		return 0;
	}
}

OptionType EuropeanDigitalCallOption::getOptionType() const {
	return _type;
}
