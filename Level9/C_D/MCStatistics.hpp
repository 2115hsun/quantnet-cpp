/*
 * Objective: Declaration of my generic functions for the standard deviation
 *            and standard error of the Monte Carlo prices (Group D).
 */

#ifndef MCSTATISTICS_HPP
#define MCSTATISTICS_HPP

#include <vector>
#include <cmath>

namespace Dave::Options {
template <typename Container>
double SD(const Container& payoffs, double r, double t)
{
    double sum = 0.0, sumSq = 0.0;
    double M = static_cast<double>(payoffs.size());
    for (const auto& payoff : payoffs)
    {
        sum += payoff;
        sumSq += payoff * payoff;
    }
    return sqrt((sumSq - sum*sum/M) / (M - 1)) * exp(-r*t);
}

template <typename Container>
double SE(const Container& payoffs, double r, double t)
{
    double sd = SD(payoffs, r, t);
    double M = static_cast<double>(payoffs.size());
    return sd / sqrt(M);
}
} // namespace Dave::Options

#endif
