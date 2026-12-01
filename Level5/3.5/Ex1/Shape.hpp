/*
 * Objective: Declaration of the Shape base class (the ID every shape has).
 * Changes:   ToString() is virtual
 */

#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <string>

namespace Dave::CAD
{
    class Shape
    {
    private:
        int m_id; // ID number, set to a random number
    public:
        Shape(); // Default constructor, gives the shape a random ID
        Shape(const Shape& source); // Copy constructor, copies the ID
        ~Shape(); // Destructor
        Shape& operator = (const Shape& source); // Assignment operator, copies the ID

        virtual std::string ToString() const; // virtual: the Object type will determine which ToString() is called at runtime
        int ID() const; // Getter for the ID
    };
}

#endif
