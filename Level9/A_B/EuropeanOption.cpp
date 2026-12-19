/*
 * Objective: Implementation of the EuropeanOption class by using struct and member functions.
 * Named fields S, K, T, r, sig, b. S included so ranges of S use the same mechanism as any other parameter
 */

#include "EuropeanOption.hpp"
#include "OptionException.hpp"
#include <cmath> 
#include <sstream>
#include <boost/math/distributions/normal.hpp>

namespace Dave::Options {

    // Constructor implementation for the EuropeanOption class
    EuropeanOption::EuropeanOption(const OptionParams& params, OptionType type)
        : Option(params, type)
    {
        Validate(params, type);
    }

    // Copy constructor implementation for the EuropeanOption class
    EuropeanOption::EuropeanOption(const EuropeanOption& source)
        : Option(source)
    {
        Validate(source.GetParams(), source.GetType());
    }

    // Destructor 
    EuropeanOption::~EuropeanOption() {}

    // Assignment operator 
    EuropeanOption& EuropeanOption::operator=(const EuropeanOption& source)
    {
        if (this == &source)
            return *this;

        Option::operator=(source);
        Validate(source.GetParams(), source.GetType());
        return *this;
    }

    // Validate function 
    void EuropeanOption::Validate(const OptionParams& params, OptionType type) const
    {
        Option::Validate(params, type);
        if (params.T <= 0.0)
            throw InvalidParameterException("Time to maturity T must be positive.");
    }


    // D1 and D2 
    // Obtaining the parameters for D1 and D2 calculations
    double EuropeanOption::D1() const
    {
        double S = GetParams().S;
        double K = GetParams().K;
        double T = GetParams().T;
        double sig = GetParams().sig;
        double b = GetParams().b;

        return (std::log(S / K) + (b + (sig * sig) / 2.0) * T) / (sig * std::sqrt(T));
    }

    double EuropeanOption::D2() const
    {
        return D1() - GetParams().sig * std::sqrt(GetParams().T);
    }

    // Risk Neutral Probability 
    // Standard normal with Boost, retunring its cdf at x
    double EuropeanOption::N(double x) const
    {
        boost::math::normal_distribution<> dist(0.0, 1.0);
        return cdf(dist, x);
    };

    // Pricing formulas 
    double EuropeanOption:: Price() const
    {
        double S = GetParams().S;
        double K = GetParams().K;
        double T = GetParams().T;
        double b = GetParams().b;
        double r = GetParams().r;
        double d1 = D1();
        double d2 = D2();

        if (GetType() == OptionType::Call)
            return S * std::exp((b - r) * T) * N(d1) - K * std::exp(-r * T) * N(d2);
        else
            return K * std::exp(-r * T) * N(-d2) - S * std::exp((b - r) * T) * N(-d1);
    }

    // Put-Call Parity functions
    double EuropeanOption::ParityRHS() const
    {
        double K = GetParams().K;
        double T = GetParams().T;
        double r = GetParams().r;
        double S = GetParams().S;
        double b = GetParams().b;
        return S * std::exp((b - r) * T) - K * std::exp(-r * T);
    }

// Parity price calculation returns the opposite type's price 
    double EuropeanOption::ParityPrice() const
    {
        if (GetType() == OptionType::Call)
            return Price() - ParityRHS();
        else
            return Price() + ParityRHS();
    }

    bool EuropeanOption::ParityHolds(double call, double put, double tol) const // Checks a given call and put price against the parity relation
    {
        return std::abs(call - put - ParityRHS()) < tol;
    }

    // Probability density function of the standard normal distribution
    double EuropeanOption::n(double x) const
    {
        boost::math::normal_distribution<> dist(0.0, 1.0);
        return pdf(dist, x);
    }

    // Delta and Gamma functions, which override the divided difference approximations in the base Option class
    double EuropeanOption::Delta() const
    {
        double T = GetParams().T;
        double r = GetParams().r;
        double b = GetParams().b;
        double d1 = D1();
        if (GetType() == OptionType::Call)
            return std::exp((b - r) * T) * N(d1);
        else
            return std::exp((b - r) * T) * (N(d1) - 1.0);
    }

    double EuropeanOption::Gamma() const
    {
        double T = GetParams().T;
        double r = GetParams().r;
        double b = GetParams().b;
        double S = GetParams().S;
        double d1 = D1();
        return std::exp((b - r) * T) * n(d1) / (S * GetParams().sig * std::sqrt(T));
    }

} // namespace Dave::Options
