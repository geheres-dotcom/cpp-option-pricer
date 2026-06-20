#include "Option.h"
#include <vector>

Option::Option(double a): _expiry(a){}

double Option::getExpiry() {
	return _expiry;
}

double Option::payoffPath(std::vector<double> asset_prices) const {
	return payoff(asset_prices.back());
}
