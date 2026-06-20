#include "AsianOption.h"
#include <vector>

AsianOption::AsianOption(std::vector<double> time): Option(time.back()), time_steps(time){}

std::vector<double> AsianOption::getTimeSteps() const {
	return time_steps;
}

double AsianOption::payoffPath(std::vector<double> prices) const {
	if (prices.empty()) {
		return 0.0;
	}

	double sum = 0;
	for (int i = 0; i < prices.size(); i++) {
		sum += prices[i];
	}
	return payoff( sum / prices.size());
}