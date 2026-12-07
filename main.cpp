#include <iostream>

#include "option_pricer.h"

int main() {
    Option call = {OptionType::Call, 100.0, 100.0, 0.05, 0.2, 1.0};
    Option put = {OptionType::Put, 100.0, 100.0, 0.05, 0.2, 1.0};

    std::cout << "Spot 100, strike 100, rate 5%, volatility 20%, 1 year\n\n";

    std::cout << "Black-Scholes call " << blackScholesPrice(call)
              << ", delta " << blackScholesDelta(call) << "\n";
    std::cout << "Black-Scholes put  " << blackScholesPrice(put)
              << ", delta " << blackScholesDelta(put) << "\n\n";

    MonteCarloResult callResult = monteCarloPrice(call, 100000);
    MonteCarloResult putResult = monteCarloPrice(put, 100000);
    std::cout << "Monte Carlo call " << callResult.price
              << " (standard error " << callResult.standardError << ")\n";
    std::cout << "Monte Carlo put  " << putResult.price
              << " (standard error " << putResult.standardError << ")\n";
    return 0;
}
