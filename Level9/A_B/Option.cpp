/*
 * Objective: Implementation of the Option class.
 */

#include "Option.hpp"
#include <sstream>

namespace Dave::Options {
// constructor
Option::Option(const OptionParams& params, OptionType type)
    : m_params(params), m_type(type)
{
    Validate(params, type);
}

// copy constructor
Option::Option(const Option& source)
    : m_params(source.m_params), m_type(source.m_type)
{
    Validate(source.m_params, source.m_type);
}

// Destructor
Option::~Option() {}

// Assignment operator
Option& Option::operator = (const Option& source)
{
    if (this == &source)
        return *this;
    m_params = source.m_params;
    m_type = source.m_type;
    Validate(m_params, m_type);
    return *this;
}

// Getters 
const OptionParams& Option::GetParams() const { return m_params; }
OptionType Option::GetType() const { return m_type; }

// setters
void Option::SetParams(const OptionParams& params)
{
    Validate(params, m_type);
    m_params = params;
}

void Option::SetType(OptionType type)
{
    Validate(m_params, type);
    m_type = type;
}

void Option::toggle()
{
    OptionType newType = (m_type == OptionType::Call) ? OptionType::Put : OptionType::Call;
    Validate(m_params, newType);
    m_type = newType;
}

// Validate (base rules only), only checking S, K, and sigma, since perpetual option has no T
void Option::Validate(const OptionParams& params, OptionType type) const 
{
    if (params.S <= 0)
    {
        std::stringstream ss;
        ss << "Invalid spot price: " << params.S;
        throw InvalidParameterException(ss.str());
    }
    if (params.K <= 0)
    {
        std::stringstream ss;
        ss << "Invalid strike price: " << params.K;
        throw InvalidParameterException(ss.str());
    }
    if (params.sig <= 0)
    {
        std::stringstream ss;
        ss << "Invalid volatility: " << params.sig;
        throw InvalidParameterException(ss.str());
    }

}

// Stubs 
double Option::Delta() const {return 0.0;}
double Option::Gamma() const {return 0.0;}

double Option::DeltaFD(double h) const { return 0.0; }
double Option::GammaFD(double h) const { return 0.0; }

} // namespace Dave::Options
