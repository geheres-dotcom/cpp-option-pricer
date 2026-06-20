#pragma once
#include "CallOption.h"
#include "PutOption.h"
#include "EuropeanDigitalCallOption.h"
#include "EuropeanDigitalPutOption.h"
#include "Option.h"


class BlackScholesPricer {
private:
	Option* option;

	double asset_price;
	double interest_rate;
	double volatility;

public:
	BlackScholesPricer(PutOption*, double, double, double);
	BlackScholesPricer(CallOption*, double, double, double);

	BlackScholesPricer(EuropeanDigitalCallOption*, double, double, double);
	BlackScholesPricer(EuropeanDigitalPutOption*, double, double, double);

	double operator()();
	double delta();
};
