#include "option_pricer.h"

#include <algorithm>
#include <cmath>
#include <random>

// standard normal CDF
double normalCdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double computeD1(const Option& option) {
    double numerator = std::log(option.spot / option.strike) +
                       (option.rate + 0.5 * option.volatility * option.volatility) * option.timeToExpiry;
    return numerator / (option.volatility * std::sqrt(option.timeToExpiry));
}

double blackScholesPrice(const Option& option) {
    double d1 = computeD1(option);
    double d2 = d1 - option.volatility * std::sqrt(option.timeToExpiry);
    double discountedStrike = option.strike * std::exp(-option.rate * option.timeToExpiry);

    if (option.type == OptionType::Call) {
        return option.spot * normalCdf(d1) - discountedStrike * normalCdf(d2);
    }
    return discountedStrike * normalCdf(-d2) - option.spot * normalCdf(-d1);
}

double blackScholesDelta(const Option& option) {
    double d1 = computeD1(option);
    if (option.type == OptionType::Call) {
        return normalCdf(d1);
    }
    return normalCdf(d1) - 1.0;
}

MonteCarloResult monteCarloPrice(const Option& option, int paths) {
    std::mt19937 generator(42);  // fixed seed, so the result is the same every run
    std::normal_distribution<double> normal(0.0, 1.0);

    double time = option.timeToExpiry;
    double drift = (option.rate - 0.5 * option.volatility * option.volatility) * time;
    double volatilityPart = option.volatility * std::sqrt(time);
    double discount = std::exp(-option.rate * time);

    double sum = 0.0;
    double sumOfSquares = 0.0;
    for (int i = 0; i < paths; i++) {
        // stock price at expiry
        double randomNumber = normal(generator);
        double endPrice = option.spot * std::exp(drift + volatilityPart * randomNumber);

        double payoff;
        if (option.type == OptionType::Call) {
            payoff = std::max(endPrice - option.strike, 0.0);
        } else {
            payoff = std::max(option.strike - endPrice, 0.0);
        }

        double value = discount * payoff;
        sum = sum + value;
        sumOfSquares = sumOfSquares + value * value;
    }

    double mean = sum / paths;
    double variance = sumOfSquares / paths - mean * mean;
    return {mean, std::sqrt(variance / paths)};
}
