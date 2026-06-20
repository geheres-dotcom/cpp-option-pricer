#pragma once
#include "Option.h"
#include <vector>

class BlackScholesMCPricer {
private:
	Option* option;
	double initial_price;
	double interest_rate;
	double volatility;

	int nb_paths;
	double sum_payoffs;
	double sum_sq_payoffs;

public:
	BlackScholesMCPricer(Option*, double, double, double);
	int getNbPaths() const;
	void generate(int);
	double operator()() const;
	std::vector<double> confidenceInterval() const;

};