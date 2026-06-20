#include "BlackScholesPricer.h"
#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"
#include "Option.h"
#include "PutOption.h"
#include "CallOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"

#include <cmath>
#include <iomanip>

BlackScholesPricer::BlackScholesPricer(CallOption* opt, double price, double interest, double vol) : option(opt), asset_price(price), interest_rate(interest), volatility(vol) {}
BlackScholesPricer::BlackScholesPricer(PutOption* opt, double price, double interest, double vol) : option(opt), asset_price(price), interest_rate(interest), volatility(vol) {}
BlackScholesPricer::BlackScholesPricer(EuropeanDigitalCallOption* opt, double price, double interest, double vol) : option(opt), asset_price(price), interest_rate(interest), volatility(vol) {}
BlackScholesPricer::BlackScholesPricer(EuropeanDigitalPutOption* opt, double price, double interest, double vol) : option(opt), asset_price(price), interest_rate(interest), volatility(vol) {}

double N(double x) // Phi(-inf, x) aka normalCDF(x)
{
	return std::erfc(-x / std::sqrt(2)) * 0.5;
}

double BlackScholesPricer::operator()() {
	double d1 = (std::log(asset_price / option->getStrike() + (interest_rate + volatility * volatility / 2) * option->getExpiry()) / (volatility * std::sqrt(option->getExpiry())));
	double d2 = d1 - volatility * std::sqrt(option->getExpiry());
	if (option->getOptionType() == OptionType::call) {
		return asset_price * N(d1) - option->getStrike() * std::exp(-interest_rate * option->getExpiry()) * N(d2);
	}
	else if (option->getOptionType() == OptionType::put) {
		return  option->getStrike() * std::exp(-interest_rate * option->getExpiry()) * N(-d2) - asset_price * N(-d1);
	}
	throw std::invalid_argument("Option must be either call or put.");
}

double BlackScholesPricer::delta() {
	double d1 = (std::log(asset_price / option->getStrike()) + (interest_rate + volatility * volatility / 2) * option->getExpiry()) / (volatility * std::sqrt(option->getExpiry()));
	if (option->getOptionType() == OptionType::put) {
		return N(d1) - 1;
	}
	else if (option->getOptionType() == OptionType::call) {
		return  N(d1);
	}
	throw std::invalid_argument("Option must be either call or put.");
}