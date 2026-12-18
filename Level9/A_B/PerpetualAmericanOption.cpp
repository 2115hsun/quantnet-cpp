/*
 * Objective: Implementation of the PerpetualAmericanOption class.
 */

#include "PerpetualAmericanOption.hpp"
#include "OptionException.hpp"
#include <cmath> 
#include <sstream>

namespace Dave::Options {

    // Constructor implementation for the PerpetualAmericanOption class
    PerpetualAmericanOption::PerpetualAmericanOption(const OptionParams& params, OptionType type)
        : Option(params, type)
    {
        Validate(params, type);
    }

    // Copy constructor implementation for the PerpetualAmericanOption class
    PerpetualAmericanOption::PerpetualAmericanOption(const PerpetualAmericanOption& source)
        : Option(source)
    {
        Validate(source.GetParams(), source.GetType());
    }

    // Destructor 
    PerpetualAmericanOption::~PerpetualAmericanOption() {}

    // Assignment operator 
    PerpetualAmericanOption& PerpetualAmericanOption::operator=(const PerpetualAmericanOption& source)
    {
        if (this == &source)
            return *this;

        Option::operator=(source);
        Validate(source.GetParams(), source.GetType());
        return *this;
    }

    // Validate function for perpetual American options
    void PerpetualAmericanOption::Validate(const OptionParams& params, OptionType type) const
    {
        Option::Validate(params, type);
        if (type == OptionType::Call && params.b >= params.r)
            throw InvalidParameterException("For a call option, b must be less than r.");
    }

    // Y1 and Y2 calculations for perpetual American options
    double PerpetualAmericanOption::Y1() const
    {
        double sig = GetParams().sig;
        double b = GetParams().b;
        double r = GetParams().r;
        return (1.0 / 2.0) - (b / (sig * sig)) + std::sqrt(std::pow((b / (sig * sig) - 1.0 / 2.0), 2.0) + 2.0 * r / (sig * sig));
    }

    double PerpetualAmericanOption::Y2() const
    {
        double sig = GetParams().sig;
        double b = GetParams().b;
        double r = GetParams().r;
        return (1.0 / 2.0) - (b / (sig * sig)) - std::sqrt(std::pow((b / (sig * sig) - 1.0 / 2.0), 2.0) + 2.0 * r / (sig * sig));
    }

    // Pricing formulas 
    double PerpetualAmericanOption:: Price() const
    {
        double S = GetParams().S;
        double K = GetParams().K;
        double y1 = Y1();
        double y2 = Y2();

        if (GetType() == OptionType::Call)
            return (K / (y1 - 1.0)) * std::pow(((y1 - 1.0) / y1) * (S / K), y1);
        else
            return (K / (1.0 - y2)) * std::pow(((y2 - 1.0) / y2) * (S / K), y2);
    }


} // namespace Dave::Options