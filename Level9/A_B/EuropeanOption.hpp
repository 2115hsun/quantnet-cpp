/*
 * Objective: Implementation of the EuropeanOption class by using struct and member functions.
 */

#ifndef EUROPEANOPTION_HPP
#define EUROPEANOPTION_HPP
#include "OptionParams.hpp"
#include "Option.hpp"


namespace Dave::Options {
class EuropeanOption: public Option
{
public:
    EuropeanOption(const OptionParams& params, OptionType type); // Constructor
    EuropeanOption(const EuropeanOption& source); // Copy constructor
    virtual ~EuropeanOption(); // Destructor
    EuropeanOption& operator=(const EuropeanOption& source); // Assignment operator

    // Price() overrides the pure virtual function in the base class Option
    double Price() const override;

    // Parity function to check put-call parity
    double ParityPrice() const;
    bool ParityHolds(double call, double put, double tol) const;

    double Delta() const override; // virtual function for delta
    double Gamma() const override; // virtual function for gamma

protected:
    void Validate(const OptionParams& params, OptionType type) const override; // Validation function


private:
    double D1() const; // Helper function to calculate d1 in the Black-Scholes formula
    double D2() const; // Helper function to calculate d2 in the Black-Scholes formula
    double N(double x) const; // Helper function to calculate the cumulative distribution function of the standard normal distribution
    double n(double x) const; // Helper function to calculate the probability density function of the standard normal distribution
    double ParityRHS() const; // Helper function to calculate the right-hand side of the put-call parity equation

};
} // namespace Dave::Options

#endif
