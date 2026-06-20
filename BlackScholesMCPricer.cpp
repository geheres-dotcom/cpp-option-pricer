#include "BlackScholesMCPricer.h"
#include "Option.h"
#include "AsianOption.h"
#include "MT.h"

#include <vector>

BlackScholesMCPricer::BlackScholesMCPricer(Option* opt, double price, double rate, double vol) : option(opt), initial_price(price), interest_rate(rate), volatility(vol), nb_paths(0), sum_payoffs(0.0), sum_sq_payoffs(0.0) {}

int BlackScholesMCPricer::getNbPaths() const {
	return nb_paths;
}

void BlackScholesMCPricer::generate(int paths) {
	std::vector<double> time_steps;

	AsianOption* asianOpt = dynamic_cast<AsianOption*>(option);

	if (option->isAsian()) {
		time_steps = asianOpt->getTimeSteps();
	}
	else {
		time_steps = { option->getExpiry() };
	}
    for (int i = 0; i < paths; ++i) {
        std::vector<double> path;
        double current_S = initial_price;
        double current_t = 0.0;

        for (double next_t : time_steps) {
            double dt = next_t - current_t;

            double Z = MT::rand_norm();

            current_S *= std::exp((interest_rate - 0.5 * volatility * volatility) * dt + volatility * std::sqrt(dt) * Z);

            path.push_back(current_S);
            current_t = next_t;
        }
        double payoff = option->payoffPath(path);

        sum_payoffs += payoff;             
        sum_sq_payoffs += payoff * payoff;  
    }

    nb_paths += paths;
}

double BlackScholesMCPricer::operator()() const {
    if (nb_paths == 0) {
        throw std::runtime_error("Estimation impossible : aucun chemin généré.");
    }

    double mean_payoff = sum_payoffs / nb_paths;
    double T = option->getExpiry();

    return std::exp(-interest_rate * T) * mean_payoff;
}
std::vector<double> BlackScholesMCPricer::confidenceInterval() const {
    double N = static_cast<double>(nb_paths);
    double T = option->getExpiry();

    double mean = sum_payoffs / N;
    double variance = (sum_sq_payoffs - N * mean * mean) / (N - 1);

    double std_dev = std::sqrt(variance);

    double discount_factor = std::exp(-interest_rate * T);
    double error_margin = 1.96 * (std_dev / std::sqrt(N)) * discount_factor;
    double price = (*this)();

    return { price - error_margin, price + error_margin };
}