#pragma once
#include "AmericanOption.h"
class AmericanPutOption : public AmericanOption
{
private:
	OptionType _type = OptionType::put;
public:
	AmericanPutOption(double, double);
	double payoff(double) const override;
	OptionType getOptionType() const override;
};

