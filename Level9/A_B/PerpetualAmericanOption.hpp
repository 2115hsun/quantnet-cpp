/*
 * Objective: Declaration of the PerpetualAmericanOption class (exact prices for
 *            perpetual American options, Group B).
 */

#ifndef PERPETUALAMERICANOPTION_HPP
#define PERPETUALAMERICANOPTION_HPP
#include "Option.hpp"

namespace Dave::Options {
class PerpetualAmericanOption: public Option
{
public:
    PerpetualAmericanOption(const OptionParams& params, OptionType type); // Constructor
    PerpetualAmericanOption(const PerpetualAmericanOption& source); // Copy constructor
    virtual ~PerpetualAmericanOption(); // Destructor
    PerpetualAmericanOption& operator=(const PerpetualAmericanOption& source); // Assignment operator

    // Price() overrides the pure virtual function in the base class Option
    double Price() const override;

protected:
    void Validate(const OptionParams& params, OptionType type) const override; // Validation function


private:
    double Y1() const; // Helper function to calculate y1 in the perpetual American option formula
    double Y2() const; // Helper function to calculate y2 in the perpetual American option formula

};
} // namespace Dave::Options

#endif