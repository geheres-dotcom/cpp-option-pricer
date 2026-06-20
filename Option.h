#pragma once
#include <iostream>
#include <vector>

enum class OptionType { call, put };

class Option {
protected:
	double _expiry;

public:
	Option(double);
	virtual double payoff(double) const = 0;
	double getExpiry();

	virtual double getStrike() const = 0;
	virtual OptionType getOptionType() const = 0;
	virtual double payoffPath(std::vector<double>) const;

	virtual bool isAsian() const {
		return false;
	}
	virtual bool isAmericanOption() const {
		return false;
	}

};

