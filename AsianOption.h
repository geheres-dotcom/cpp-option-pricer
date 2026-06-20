#pragma once
#include "Option.h"

#include <vector>

class AsianOption : public Option {
private:
	std::vector<double> time_steps;

public:
	AsianOption(std::vector<double>);
	std::vector<double> getTimeSteps() const;
	double payoffPath(std::vector<double>) const override;
	bool isAsian() const override {
		return true;
	}
};