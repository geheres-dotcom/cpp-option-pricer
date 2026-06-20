# C++ Option Pricing Library

> An object-oriented option pricing library in modern C++, supporting European, digital, American and Asian options through three independent pricing engines: closed-form Black–Scholes, the Cox–Ross–Rubinstein binomial tree, and Monte-Carlo simulation.
>
> *Bibliothèque de pricing d'options en C++ orienté objet — Black-Scholes, arbre binomial CRR et Monte-Carlo.*

![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Build](https://img.shields.io/badge/build-g++%20%2F%20MSVC-success?style=flat-square)
![License](https://img.shields.io/badge/license-MIT-blue?style=flat-square)

---

## ✨ Features

- **Four option families** behind a single polymorphic `Option` interface
  - European vanilla (call / put)
  - European digital — cash-or-nothing (call / put)
  - American (call / put), with early-exercise handling
  - Asian — arithmetic-average, path-dependent (call / put)
- **Three pricing engines**
  - `BlackScholesPricer` — closed-form price **and** delta for European options
  - `CRRPricer` — Cox–Ross–Rubinstein binomial tree, with optional closed-form binomial summation and American early exercise
  - `BlackScholesMCPricer` — Monte-Carlo under geometric Brownian motion, with a 95% confidence interval
- **Generic `BinaryTree<T>`** template backing the lattice methods
- **`MT` singleton** wrapping a Mersenne-Twister (`std::mt19937`) for reproducible-by-design random sampling
- Defensive **input validation** (non-negative expiry/strike, no-arbitrage check on the tree, Asian options rejected by the lattice pricer)

---

## 🧩 Class Hierarchy

```
Option  (abstract)
├── EuropeanVanillaOption  (abstract)
│   ├── CallOption
│   └── PutOption
├── EuropeanDigitalOption  (abstract)
│   ├── EuropeanDigitalCallOption
│   └── EuropeanDigitalPutOption
├── AmericanOption  (abstract)
│   ├── AmericanCallOption
│   └── AmericanPutOption
└── AsianOption  (abstract)        // overrides payoffPath() with the arithmetic average
    ├── AsianCallOption
    └── AsianPutOption
```

The base class exposes the pure-virtual contract `payoff()`, `getStrike()`, `getOptionType()`, plus virtual hooks `payoffPath()`, `isAsian()` and `isAmericanOption()` that let each pricer dispatch correctly without `dynamic_cast` chains.

---

## ⚙️ Pricing Engines

| Engine | Class | Handles | Key methods |
|---|---|---|---|
| Black–Scholes (closed form) | `BlackScholesPricer` | European vanilla & digital | `operator()` → price, `delta()` |
| Binomial tree | `CRRPricer` | European & American (vanilla/digital) | `compute()`, `operator()(closed_form)`, `getExercise(n, i)` |
| Monte-Carlo | `BlackScholesMCPricer` | Any option, incl. path-dependent Asian | `generate(paths)`, `operator()`, `confidenceInterval()` |

`CRRPricer` offers two constructors: one from `(up, down, interest_rate)` directly, and one from `(r, volatility)` that derives the up/down factors from the time step. It throws if the model admits arbitrage or if an Asian option is passed in.

---

## 🚀 Build & Run

The project is plain C++17 with no external dependencies.

```bash
# from the repository root
g++ -std=c++17 -O2 *.cpp -o option_pricer
./option_pricer
```

On Windows it also builds as-is in Visual Studio (open the folder / add the files to a console project).

---

## 💡 Usage Example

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

    // 1) European call — closed-form Black–Scholes
    CallOption call(T, K);
    BlackScholesPricer bs(&call, S0, r, sigma);
    std::cout << "BS  call price = " << bs() << "  | delta = " << bs.delta() << "\n";

    // 2) European call — CRR binomial tree (100 steps)
    CRRPricer crr(&call, 100, S0, r, sigma);
    std::cout << "CRR call price = " << crr() << "\n";

    // 3) American put — CRR with early exercise
    AmericanPutOption amPut(T, K);
    CRRPricer crrAm(&amPut, 100, S0, r, sigma);
    std::cout << "CRR Am. put    = " << crrAm() << "\n";

    // 4) Asian call (monthly averaging) — Monte-Carlo
    std::vector<double> steps;
    for (int i = 1; i <= 12; ++i) steps.push_back(i * T / 12.0);
    AsianCallOption asian(steps, K);
    BlackScholesMCPricer mc(&asian, S0, r, sigma);
    mc.generate(100000);
    auto ci = mc.confidenceInterval();
    std::cout << "MC  Asian call = " << mc()
              << "  | 95% CI: [" << ci[0] << ", " << ci[1] << "]\n";

    return 0;
}
```

---

## 📁 Project Structure

```
Option.* / EuropeanVanillaOption.* / EuropeanDigitalOption.* / AmericanOption.* / AsianOption.*   → option hierarchy
CallOption.* / PutOption.* / EuropeanDigitalCallOption.* / EuropeanDigitalPutOption.*              → concrete European payoffs
AmericanCallOption.* / AmericanPutOption.* / AsianCallOption.* / AsianPutOption.*                  → concrete American & Asian payoffs
BlackScholesPricer.*       → closed-form pricer + delta
CRRPricer.*                → binomial tree pricer (uses BinaryTree)
BlackScholesMCPricer.*     → Monte-Carlo pricer (uses MT)
BinaryTree.h               → generic lattice template
MT.*                       → Mersenne-Twister RNG singleton
```

---

## 🗺️ Possible Improvements

- Cash-or-nothing closed-form for digital options (currently only the lattice/MC engines price them correctly).
- Additional Greeks (gamma, vega, theta, rho) on the analytic pricer.
- Variance-reduction for Monte-Carlo (antithetic variates, control variates).
- Geometric Asian as an analytic control variate for the arithmetic Asian.

---

## 📄 License

Released under the MIT License. <!-- ajoute un fichier LICENSE si tu veux l'afficher -->

*Author: Greg Romani — [github.com/geheres-dotcom](https://github.com/geheres-dotcom)*
