/*
 * Objective:
 *   Base class for my array exceptions, with an abstract GetMessage().
 *   I implement it here in the header.
 */

#ifndef ARRAYEXCEPTION_HPP
#define ARRAYEXCEPTION_HPP

#include <string>
#include <sstream>


namespace Dave::Containers 
{
    // Abstract base class for all Array errors 
    class ArrayException
    {
    public:
        virtual ~ArrayException() {}  // virtual destructor
        virtual std::string GetMessage() const = 0; // pure virtual GetMessage() 
    };

    // Thrown when an index is out of bounds
    class OutOfBoundsException : public ArrayException
    {
    private:
        int m_index;

    public:
        // Constructor taking the invalid index
        OutOfBoundsException(int index) : m_index(index) {}

        // Override GetMessage() to provide a descriptive error message
        std::string GetMessage() const override {
            std::ostringstream oss;
            oss << "Index out of bounds: " << m_index;
            return oss.str();
        }
    };

} // namespace Dave::Containers

#endif
