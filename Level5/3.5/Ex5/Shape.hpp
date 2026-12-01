/*
 * Objective: Declaration of the Shape base class (the ID every shape has).
 * Changes:   Added Print()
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
        virtual void Draw() const = 0; // pure virtual function with no body
        void Print() const; // added non-virtual Print() function 
        virtual ~Shape(); // virtual destructor ensures derived class destructors are called correctly
        Shape& operator = (const Shape& source); // Assignment operator, copies the ID

        virtual std::string ToString() const; // virtual: the Object type will determine which ToString() is called at runtime
        int ID() const; // Getter for the ID
    };
}

#endif
