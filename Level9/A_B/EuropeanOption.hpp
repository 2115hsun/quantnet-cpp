/*
 * Objective: Implementation of the EuropeanOption class by using struct and member functions.
 * Named fields S, K, T, r, sig, b. S included so ranges of S use the same mechanism as any other parameter
 */

#ifndef EUROPEANOPTION_HPP
#define EUROPEANOPTION_HPP
#include "OptionParams.hpp"
#include <limits>

#include <vector>

namespace Dave::Options {
enum class OptionType { Call, Put };
class EuropeanOption
{
private:
    double S; // Spot price of the underlying asset
    double K; // Strike price of the option 
    double T; // Time to maturity (in years)
    double r; // Risk-free interest rate
    double sig; // Volatility of the underlying asset
    double b; // Cost of carry
    
public:

};
} // namespace Dave::Options

#endif
