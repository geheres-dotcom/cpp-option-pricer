#include "CRRPricer.h"
#include "BinaryTree.h"
#include "AmericanOption.h"
#include <iostream>
#include <vector>
#include <cmath>

bool CRRPricer::getExercise(int n, int i) const {
	return tree_Americain.getNode(n, i);
}
CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double r,
	double volatility) : option(option), depth(depth), asset_price(asset_price) {
	if (option->isAsian()) {
		throw std::invalid_argument("An Asian Option cannot be priced with the CRR Pricer.");
	}
	double h = option->getExpiry() / depth;
	up = std::exp((r + (volatility * volatility) / 2.0) * h + volatility * std::sqrt(h)) - 1.0;
	down = std::exp((r + (volatility * volatility) / 2.0) * h - volatility * std::sqrt(h)) - 1.0;
	interest_rate = std::exp(r * h) - 1.0;
	tree.setDepth(depth + 1);
	tree_Americain.setDepth(depth + 1);
}

CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double up,
	double down, double interest_rate) : option(option), depth(depth), asset_price(asset_price), up(up), down(down), interest_rate(interest_rate) {
	if (option->isAsian()) {
		throw std::invalid_argument("An Asian Option cannot be priced with the CRR Pricer.");
	}
	if ((interest_rate <= down) || (interest_rate >= up)) {
		throw std::invalid_argument("The model admits arbitrage (Down>R or Up<R).");
	}
	tree.setDepth(depth + 1);
	tree_Americain.setDepth(depth + 1);
}

void CRRPricer::compute() {
	std::cout << "CRR depth   = " << depth << std::endl;
	std::cout << "Tree depth  = " << tree._depth << std::endl;
	std::cout << "Level sizes : ";
	for (int k = 0; k < tree._depth; k++)
		std::cout << tree._tree[k].size() << " ";
	std::cout << std::endl;

	double q = (interest_rate - down) / (up - down);
	if (q < 0 || q > 1) {
		throw std::runtime_error("Invalid risk-neutral probability q");
	}
	tree.setNode(0, 0, asset_price);
	for (int n = 0; n <= depth; n++) {
		for (int i = 0; i <= n; i++) {
			tree.setNode(n, i, asset_price * (std::pow((1 + up), i)) * (std::pow((1 + down), n - i)));
		}
	}
	for (int i = 0; i <= depth; i++) {
		tree.setNode(depth, i, option->payoff(tree.getNode(depth, i)));
	}
	if (option->isAmericanOption()) {
		for (int n = depth - 1; n >= 0; n--) {
			for (int i = 0; i <= n; i++) {
				double a = (q * tree.getNode(n + 1, i + 1) + (1 - q) * tree.getNode(n + 1, i)) / (1 + interest_rate);
				double b = asset_price * pow(1 + up, i) * pow(1 + down, n - i);
				double c = option->payoff(b);
				if (c >= a) {
					tree_Americain.setNode(n, i, true);
					tree.setNode(n, i, c);
				}
				else {
					tree_Americain.setNode(n, i, false);
					tree.setNode(n, i, a);
				}

			}
		}
	}
	else {
		for (int n = depth - 1; n >= 0; n--) {
			for (int i = 0; i <= n; i++) {
				tree.setNode(n, i, (q * tree.getNode(n + 1, i + 1) + (1 - q) * tree.getNode(n + 1, i)) / (1 + interest_rate));
			}
		}
	}

	is_computed = true;
}

double CRRPricer::get(int n, int i) { return tree.getNode(n, i); }

double binom(int n, int k) {
	if (k < 0 || k > n) {
		return 0.0;
	}
	if (k > n - k) {
		k = n - k;
	}

	double c = 1.0;
	for (int i = 1; i <= k; ++i) {
		c *= (n - (k - i));
		c /= i;
	}
	return c;
}

double CRRPricer::operator()(bool closed_form) {
	if (!is_computed) {
		compute();
	}
	if (closed_form) {
		double q = (interest_rate - down) / (up - down);
		if (q < 0 || q > 1) {
			throw std::runtime_error("Invalid risk-neutral probability q");
		}
		double price = 0;
		for (int k = 0; k <= depth; k++) {
			price += binom(depth, k) * pow(q, k) * pow(1 - q, depth - k) * get(depth, k);
		}
		return price / pow(1 + interest_rate, depth);
	}
	return tree.getNode(0, 0);
}

