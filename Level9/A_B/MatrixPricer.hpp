/*
 * Objective: Declaration of the MatrixPricer template: give it a matrix of
 *            option parameters and it returns a matrix of results. Compute
 *            picks what is calculated (price, delta, gamma, or a divided
 *            difference greek) through the functors below.
 */

#ifndef MATRIXPRICER_HPP
#define MATRIXPRICER_HPP

#include <vector>
#include "Option.hpp"

namespace Dave::Options {
// Functors: each one returns one number for an option
struct PriceOf
{
    double operator () (const Option& option) const { return option.Price(); }
};

struct DeltaOf
{
    double operator () (const Option& option) const { return option.Delta(); }
};

struct GammaOf
{
    double operator () (const Option& option) const { return option.Gamma(); }
};

struct DeltaFDOf
{
    double m_h; // Step size for the divided difference
    explicit DeltaFDOf(double h) : m_h(h) {}
    double operator () (const Option& option) const { return option.DeltaFD(m_h); }
};

struct GammaFDOf
{
    double m_h; // Step size for the divided difference
    explicit GammaFDOf(double h) : m_h(h) {}
    double operator () (const Option& option) const { return option.GammaFD(m_h); }
};

template <typename Compute>
class MatrixPricer
{
private:
    Compute m_compute; // What to calculate for each set of parameters

public:
    explicit MatrixPricer(const Compute& compute = Compute()) : m_compute(compute) {}

    // One result per OptionParams in the matrix, in the same shape
    std::vector<std::vector<double>> Price(Option& option,
        const std::vector<std::vector<OptionParams>>& params) const;
};

// TODO: define MatrixPricer<Compute>::Price() here (templates stay in the header)
} // namespace Dave::Options

#endif
