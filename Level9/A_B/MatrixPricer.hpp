/*
 * Objective: Declaration of the MatrixPricer template and its functors.
 */

#include "Option.hpp"
#ifndef PRICEOF_HPP
#define PRICEOF_HPP
#include <cmath>

namespace Dave::Options {
struct PriceOf
{
    double operator()(const Option& o) const
    {
        return o.Price();
    }
};

template <typename Compute>
std::vector<double> PriceRow(const std::vector<OptionParams>& row,
                             Option& option, Compute compute)
{
    std::vector<double> results;
    for (const OptionParams& p : row)
    {
        option.SetParams(p);
        results.push_back(compute(option));
    }
    return results;
    // Return the computed row of option prices
};

template <typename Compute>
std::vector<std::vector<double>> MatrixPricer(const std::vector<std::vector<OptionParams>>& grid,
                                              Option& option, Compute compute)
{
    std::vector<std::vector<double>> results;
    for (const std::vector<OptionParams>& row : grid)
    {
        results.push_back(PriceRow(row, option, compute));
    }
    return results;
}

} // namespace Dave::Options

#endif // PRICEOF_HPP
