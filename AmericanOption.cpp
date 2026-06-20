#include "AmericanOption.h"
#include "Option.h"

bool AmericanOption::isAmericanOption() const
{
	return true;
}
AmericanOption::AmericanOption(double a, double b) : Option(a), _strike(b) {
	if ((a < 0) || (b < 0)) {
		throw std::invalid_argument("Expiry and strike must be nonnegative");
	}
}
double AmericanOption::getStrike() const {
	return _strike;
}
