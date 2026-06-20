#include "EuropeanVanillaOption.h"
#include "Option.h"

EuropeanVanillaOption::EuropeanVanillaOption(double a, double b) : Option(a), _strike(b) {
	if ((a < 0) || (b < 0)) {
		throw std::invalid_argument("Expiry and strike must be nonnegative");
	}
}

double EuropeanVanillaOption::getStrike() const {
	return _strike;
}

