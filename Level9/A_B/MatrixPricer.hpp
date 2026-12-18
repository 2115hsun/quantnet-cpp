/*
 * Objective: Declaration of the MatrixPricer template and its functors.
 */

#include "Option.hpp"
#ifndef MATRIXPRICER_HPP
#define MATRIXPRICER_HPP
#include <cmath>
#include <vector>

namespace Dave::Options {
struct PriceOf // Functor to compute the price of an option
{
    double operator()(const Option& o) const
    {
        return o.Price();
    }
};

struct DeltaOf // Functor to compute the delta of an option
{
    double operator()(const Option& o) const
    {
        return o.Delta();
    }
};

struct GammaOf // Functor to compute the gamma of an option
{
    double operator()(const Option& o) const
    {
        return o.Gamma();
    }
};

struct DeltaFDOf // Functor to compute the finite difference approximation of delta
{
    double h; // remembered step size 
    explicit DeltaFDOf(double step) : h(step) {}
    double operator()(const Option& o) const
    {
        return o.DeltaFD(h);
    } 
};

struct GammaFDOf // Functor to compute the finite difference approximation of gamma
{
    double h; // remembered step size 
    explicit GammaFDOf(double step) : h(step) {}
    double operator()(const Option& o) const
    {
        return o.GammaFD(h);
    }
};

// Template function to price a row of options using the specified functor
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
    // Return the computed row of option prices or Greeks
};

// Template function to price a matrix of options using the specified functor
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

#endif // MATRIXPRICER_HPP
