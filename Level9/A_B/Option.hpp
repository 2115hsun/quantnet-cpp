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
    OptionParams mutable m_params; // Using mutable so the const member functions can bump S temporarily 
    OptionType m_type; // Call or Put

public:
    Option(const OptionParams& params, OptionType type); // Constructor
    Option(const Option& source); // Copy constructor
    virtual ~Option(); // Destructor
    Option& operator = (const Option& source); // Assignment operator

    virtual double Price() const = 0; // Pure virtual function for option price

    virtual double Delta() const; // virtual function for delta
    virtual double Gamma() const; // virtual function for gamma
    
    double DeltaFD(double h) const; // Finite difference approximation for delta
    double GammaFD(double h) const; // Finite difference approximation for gamma

    // Getters: read-only access to parameters and type
    const OptionParams& GetParams() const;
    OptionType GetType() const;

    // Setters: modify parameters and type
    void SetParams(const OptionParams& params);
    void SetType(OptionType type);

    // Flip the option type (Call <-> Put)
    void toggle(); // Flip the option type (Call <-> Put)

protected:
    virtual void Validate(const OptionParams& params, OptionType type) const; // Validate option parameters and type
    // Validation is proteced and virtual because ach option adds its own specific checks on top of the base validation
    // For example, EuropeanOption might check that T > 0, sig > 0, etc. while perpetual checks b < r for calls. 

};
} // namespace Dave::Options

#endif
