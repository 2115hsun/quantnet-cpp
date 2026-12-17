/*
 * Objective: Declaration of the PerpetualAmericanOption class: exact prices
 *            for perpetual American options (Group B). The greeks come from
 *            the divided differences in Option.
 */

#ifndef PERPETUALAMERICANOPTION_HPP
#define PERPETUALAMERICANOPTION_HPP

#include "Option.hpp"

namespace Dave::Options {
class PerpetualAmericanOption : public Option
{
public:
    PerpetualAmericanOption(const OptionParams& params, OptionType type); // Constructor
    PerpetualAmericanOption(const PerpetualAmericanOption& source); // Copy constructor
    ~PerpetualAmericanOption() override; // Destructor
    PerpetualAmericanOption& operator = (const PerpetualAmericanOption& source); // Assignment operator

    double Price() const override; // Perpetual price from y1 (call) or y2 (put)

    void Validate() const override; // Base checks plus b < r for calls
};
} // namespace Dave::Options

#endif
