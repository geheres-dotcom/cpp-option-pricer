#pragma once
#include "Option.h"
class AmericanOption : public  Option
{
protected:
	double _strike;
public:
	AmericanOption(double, double);
	bool isAmericanOption() const override;
	double getStrike() const override;

};


