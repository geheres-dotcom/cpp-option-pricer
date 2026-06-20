#pragma once

#include "Option.h"
#include "BinaryTree.h"

class CRRPricer {
private:
	Option* option;
	int depth;
	double asset_price;
	double up;
	double down;
	double interest_rate;
	bool _Node;


	BinaryTree<double> tree;
	BinaryTree<bool> tree_Americain;
	bool is_computed = false;

public:
	CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate);
	CRRPricer(Option* option, int depth, double asset_price, double r, double volatility);

	void compute();

	double get(int, int);

	double operator()(bool closed_form = false);

	bool getExercise(int, int) const;

};