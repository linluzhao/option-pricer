#include <cmath>
#include <iostream>

#include "option_pricer.h"

int failures = 0;

void check(bool ok, const char* name) {
    if (ok) {
        std::cout << "PASS " << name << "\n";
    } else {
        std::cout << "FAIL " << name << "\n";
        failures++;
    }
}

int main() {
    Option call = {OptionType::Call, 100.0, 100.0, 0.05, 0.2, 1.0};
    Option put = {OptionType::Put, 100.0, 100.0, 0.05, 0.2, 1.0};

    // textbook values for this example
    check(std::abs(blackScholesPrice(call) - 10.4506) < 0.001, "call price matches the textbook value");
    check(std::abs(blackScholesPrice(put) - 5.5735) < 0.001, "put price matches the textbook value");

    {
        // call - put = spot - strike * exp(-rate * time)
        double left = blackScholesPrice(call) - blackScholesPrice(put);
        double right = 100.0 - 100.0 * std::exp(-0.05 * 1.0);
        check(std::abs(left - right) < 1e-9, "put-call parity holds");
    }
    {
        MonteCarloResult result = monteCarloPrice(call, 200000);
        double gap = std::abs(result.price - blackScholesPrice(call));
        check(gap < 3 * result.standardError, "Monte Carlo call is within 3 standard errors");
    }
    {
        MonteCarloResult result = monteCarloPrice(put, 200000);
        double gap = std::abs(result.price - blackScholesPrice(put));
        check(gap < 3 * result.standardError, "Monte Carlo put is within 3 standard errors");
    }
    {
        // move the spot a little up and down, and see how the price changes
        Option up = call;
        Option down = call;
        up.spot = 100.01;
        down.spot = 99.99;
        double slope = (blackScholesPrice(up) - blackScholesPrice(down)) / 0.02;
        check(std::abs(slope - blackScholesDelta(call)) < 1e-5, "call delta matches the price slope");
    }

    if (failures == 0) {
        std::cout << "All tests passed\n";
        return 0;
    }
    std::cout << failures << " test(s) failed\n";
    return 1;
}
