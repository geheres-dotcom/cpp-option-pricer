#pragma once
#include "EuropeanVanillaOption.h"
#include "Option.h"

class PutOption : public EuropeanVanillaOption {
private:
	OptionType _type = OptionType::put;

public:
	PutOption(double, double);
	double payoff(double) const override;
	OptionType getOptionType() const override;
};