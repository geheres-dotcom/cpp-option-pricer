#pragma once
#include "EuropeanDigitalOption.h"
#include "Option.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption {
private:
	OptionType _type = OptionType::call;

public:
	EuropeanDigitalCallOption(double, double);
	double payoff(double) const override;
	OptionType getOptionType() const override;
};