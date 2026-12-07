#pragma once

enum class OptionType { Call, Put };

// a European option on a stock with no dividends
struct Option {
    OptionType type;
    double spot;          // stock price now
    double strike;
    double rate;          // risk-free rate, 0.05 means 5%
    double volatility;    // 0.2 means 20% a year
    double timeToExpiry;  // in years
};

struct MonteCarloResult {
    double price;
    double standardError;
};

double blackScholesPrice(const Option& option);
double blackScholesDelta(const Option& option);
MonteCarloResult monteCarloPrice(const Option& option, int paths);
