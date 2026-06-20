#pragma once
#include "Option.h"


class EuropeanDigitalOption : public Option {
protected:
	double _strike;

public:
	EuropeanDigitalOption(double, double);
	double getStrike() const override;

	friend class BlackScholesPricer;
};