#pragma once
#include "Option.h"

class EuropeanVanillaOption : public Option {
protected:
	double _strike;

public:
	EuropeanVanillaOption(double, double);
	double getStrike() const override;

	friend class BlackScholesPricer;
};