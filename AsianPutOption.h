#pragma once
#include "AsianOption.h"
#include "Option.h"
#include <vector>

class AsianPutOption : public AsianOption {
private:
	double _strike;

public:
	AsianPutOption(std::vector<double>, double);
	double payoff(double) const override;
	double getStrike() const override;
	OptionType getOptionType() const override;
};