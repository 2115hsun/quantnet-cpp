/*
 * Objective: Declaration and implementation of my option exceptions:
 *            OptionException, with an abstract GetMessage(), and
 *            InvalidParameterException, thrown when an option parameter is
 *            out of range.
 */

#ifndef OPTIONEXCEPTION_HPP
#define OPTIONEXCEPTION_HPP

#include <string>

namespace Dave::Options {
// Abstract base class for all option errors
    class OptionException
    {
    public:
        virtual ~OptionException() {} // virtual destructor
        virtual std::string GetMessage() const = 0; // pure virtual GetMessage()
    };

    // Thrown by Validate() when a parameter is out of range
    class InvalidParameterException : public OptionException
    {
    private:
        std::string m_message; // Which parameter was wrong and why

    public:
        explicit InvalidParameterException(const std::string& message) : m_message(message) {}

        std::string GetMessage() const override { return m_message; }
    };
} // namespace Dave::Options

#endif