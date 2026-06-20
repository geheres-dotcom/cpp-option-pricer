#pragma once
#include "EuropeanVanillaOption.h"
#include "Option.h"

class CallOption : public EuropeanVanillaOption {
private:
	OptionType _type = OptionType::call;

public:
	CallOption(double, double);
	double payoff(double) const override;
	OptionType getOptionType() const override;
};