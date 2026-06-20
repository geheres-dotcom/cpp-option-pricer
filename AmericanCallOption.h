#pragma once
#include "AmericanOption.h"

class AmericanCallOption : public AmericanOption
{
private:
	OptionType _type = OptionType::call;
public:
	AmericanCallOption(double, double);
	double payoff(double) const override;
	OptionType getOptionType() const override;
};

