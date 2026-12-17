/*
 * Objective: Declaration of the Option abstract base class. It holds the
 *            parameters and the option type, and gives every option
 *            divided-difference greeks and parameter checks.
 */

#ifndef OPTION_HPP
#define OPTION_HPP

#include "OptionParams.hpp"
#include "OptionException.hpp"

namespace Dave::Options {
enum class OptionType { Call, Put };

class Option
{
private:
    OptionParams m_params; // S, K, T, r, sig, b
    OptionType m_type; // Call or Put

public:
    Option(const OptionParams& params, OptionType type); // Constructor, calls Validate()
    Option(const Option& source); // Copy constructor
    virtual ~Option(); // Virtual destructor
    Option& operator = (const Option& source); // Assignment operator

    virtual double Price() const = 0; // Option price, defined by each option kind

    virtual double Delta() const; // Default: DeltaFD() with a small h
    virtual double Gamma() const; // Default: GammaFD() with a small h
    double DeltaFD(double h) const; // Delta by divided differences in S
    double GammaFD(double h) const; // Gamma by divided differences in S

    virtual void Validate() const; // Throws InvalidParameterException for a bad parameter

    void SetParams(const OptionParams& params); // Change the parameters, then Validate()
    const OptionParams& Params() const; // Getter for the parameters
    OptionType Type() const; // Getter for the option type
    void toggle(); // Switch between Call and Put
};
} // namespace Dave::Options

#endif
