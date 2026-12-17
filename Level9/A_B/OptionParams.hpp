/*
 * Objective: Declaration of the OptionParams struct: the option parameters
 *            S, K, T, r, sig and b, kept together so they can be passed around
 *            and changed as one.
 */

#ifndef OPTIONPARAMS_HPP
#define OPTIONPARAMS_HPP

namespace Dave::Options {
struct OptionParams
{
    double S; // Spot price of the underlying asset
    double K; // Strike price of the option
    double T; // Time to maturity (in years)
    double r; // Risk-free interest rate
    double sig; // Volatility of the underlying asset
    double b; // Cost of carry

    // Constructor that sets all six parameters
    OptionParams(double S_, double K_, double T_, double r_, double sig_, double b_)
        : S(S_), K(K_), T(T_), r(r_), sig(sig_), b(b_) {}
};
} // namespace Dave::Options

#endif
