#pragma once
#include "AsianOption.h"
#include "Option.h"
#include <vector>

class AsianCallOption : public AsianOption {
private:
	double _strike;

public:
	AsianCallOption(std::vector<double>, double);
	double payoff(double) const override;
	double getStrike() const override;
	OptionType getOptionType() const override;
};