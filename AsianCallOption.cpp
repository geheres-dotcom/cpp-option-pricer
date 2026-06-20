#include "AsianCallOption.h"
#include "AsianOption.h"
#include "Option.h"

#include <vector>

AsianCallOption::AsianCallOption (std::vector<double> time_steps, double strike): AsianOption(time_steps), _strike(strike){}

double AsianCallOption::payoff(double z) const {
	return std::max(z - _strike, 0.);
}

double AsianCallOption::getStrike() const {
	return _strike;
}

OptionType AsianCallOption::getOptionType() const {
	return OptionType::call;
}
