#include "EuropeanDigitalPutOption.h"
#include "EuropeanDigitalOption.h"
#include "Option.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double a, double b) : EuropeanDigitalOption(a, b) {}

double EuropeanDigitalPutOption::payoff(double z) const {
	if (z <= _strike) {
		return 1;
	}
	else {
		return 0;
	}
}

OptionType EuropeanDigitalPutOption::getOptionType() const {
	return _type;
}
