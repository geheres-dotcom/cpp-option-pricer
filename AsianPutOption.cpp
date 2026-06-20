#include "AsianPutOption.h"
#include "AsianOption.h"
#include "Option.h"

#include <vector>

AsianPutOption::AsianPutOption(std::vector<double> time_steps, double strike) : AsianOption(time_steps), _strike(strike) {}

double AsianPutOption::payoff(double z) const {
	return std::max(_strike - z, 0.);
}

double AsianPutOption::getStrike() const {
	return _strike;
}

OptionType AsianPutOption::getOptionType() const {
	return OptionType::put;
}
