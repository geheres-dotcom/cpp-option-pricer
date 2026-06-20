#pragma once
#include "EuropeanDigitalOption.h"
#include "Option.h"

class EuropeanDigitalPutOption : public EuropeanDigitalOption {
private:
	OptionType _type = OptionType::put;

public:
	EuropeanDigitalPutOption(double, double);
	double payoff(double) const override;
	OptionType getOptionType() const override;
};