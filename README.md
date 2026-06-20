# C++ Option Pricing Library

An object-oriented option pricing library written in C++. It values European, digital,
American and Asian options through three independent engines: the closed-form
Black-Scholes solution, the Cox-Ross-Rubinstein binomial tree, and Monte-Carlo
simulation.

## Overview

Every option derives from a common abstract base class, `Option`, which defines the
payoff contract and a few capability flags (`isAsian`, `isAmericanOption`). Each pricing
engine relies on this interface to value any option polymorphically, so adding a new
payoff requires no change to the pricers.

Three engines are provided:

- `BlackScholesPricer` returns the closed-form price and delta for European options.
- `CRRPricer` builds a Cox-Ross-Rubinstein binomial tree. It prices European and
  American options and handles early exercise; it rejects Asian options, which are
  path-dependent.
- `BlackScholesMCPricer` simulates geometric Brownian motion paths and returns the
  discounted expected payoff together with a 95% confidence interval. It supports
  path-dependent options such as Asians.

A generic `BinaryTree<T>` template backs the lattice methods, and an `MT` singleton
wraps a Mersenne-Twister generator (`std::mt19937`) for random sampling.

## Class hierarchy

```
Option (abstract)
├── EuropeanVanillaOption (abstract)
│   ├── CallOption
│   └── PutOption
├── EuropeanDigitalOption (abstract)
│   ├── EuropeanDigitalCallOption
│   └── EuropeanDigitalPutOption
├── AmericanOption (abstract)
│   ├── AmericanCallOption
│   └── AmericanPutOption
└── AsianOption (abstract)
    ├── AsianCallOption
    └── AsianPutOption
```

## Building

The project is standard C++17 with no external dependencies.

```
g++ -std=c++17 -O2 *.cpp -o option_pricer
./option_pricer
```

It also builds in Visual Studio on Windows by adding the source files to a console project.

## Usage

```cpp
#include "CallOption.h"
#include "AmericanPutOption.h"
#include "AsianCallOption.h"
#include "BlackScholesPricer.h"
#include "CRRPricer.h"
#include "BlackScholesMCPricer.h"
#include <iostream>

int main() {
    const double S0 = 100.0, r = 0.05, sigma = 0.20, T = 1.0, K = 100.0;

    // European call, closed-form Black-Scholes
    CallOption call(T, K);
    BlackScholesPricer bs(&call, S0, r, sigma);
    std::cout << "BS call price = " << bs() << ", delta = " << bs.delta() << "\n";

    // European call, CRR binomial tree with 100 steps
    CRRPricer crr(&call, 100, S0, r, sigma);
    std::cout << "CRR call price = " << crr() << "\n";

    // American put, CRR with early exercise
    AmericanPutOption amPut(T, K);
    CRRPricer crrAm(&amPut, 100, S0, r, sigma);
    std::cout << "CRR American put = " << crrAm() << "\n";

    // Asian call with monthly averaging, Monte-Carlo
    std::vector<double> steps;
    for (int i = 1; i <= 12; ++i) steps.push_back(i * T / 12.0);
    AsianCallOption asian(steps, K);
    BlackScholesMCPricer mc(&asian, S0, r, sigma);
    mc.generate(100000);
    auto ci = mc.confidenceInterval();
    std::cout << "MC Asian call = " << mc()
              << " (95% CI: [" << ci[0] << ", " << ci[1] << "])\n";

    return 0;
}
```

## File layout

The option hierarchy lives in `Option.*`, `EuropeanVanillaOption.*`,
`EuropeanDigitalOption.*`, `AmericanOption.*` and `AsianOption.*`, with the concrete
payoffs in the corresponding `*CallOption` and `*PutOption` files. The pricers are in
`BlackScholesPricer.*`, `CRRPricer.*` and `BlackScholesMCPricer.*`. `BinaryTree.h` holds
the lattice template and `MT.*` the random number generator.

## Possible extensions

- A cash-or-nothing closed-form for digital options (currently priced only by the
  lattice and Monte-Carlo engines).
- Further Greeks beyond delta (gamma, vega, theta, rho).
- Variance reduction for the Monte-Carlo engine, such as antithetic or control variates.

## Author

Greg Romani — github.com/geheres-dotcom
