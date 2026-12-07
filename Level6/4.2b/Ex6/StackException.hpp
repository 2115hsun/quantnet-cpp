/*
 * Objective: Declaration and implementation of my stack exceptions:
 *            StackException, StackFullException and StackEmptyException.
 */

#ifndef STACKEXCEPTION_HPP
#define STACKEXCEPTION_HPP

#include <string>
#include <sstream>

namespace Dave::Containers {

    class StackException
    {
    public:
        virtual ~StackException() {} // virtual destructor 
        virtual std::string GetMessage() const = 0; // pure virtual GetMessage()
    };

    // Exception for stack being full
    class StackFullException : public StackException
    {
    public:
        StackFullException(int size) : m_size(size) {}
        std::string GetMessage() const override
        {
            std::ostringstream oss;
            oss << "Stack is full: " << m_size; // include the maximum size in the message
            return oss.str();
        }
    private:
        int m_size;
    };

    // Exception for stack being empty
    class StackEmptyException : public StackException
    {
    public:
        std::string GetMessage() const override
        {
            return "Stack is empty.";
        }
    };

} // namespace Dave::Containers

#endif
