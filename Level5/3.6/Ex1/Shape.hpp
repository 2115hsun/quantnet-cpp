/*
 * Objective:
 *   Header for my Shape base class. It holds an id number and has a
 *   default constructor (random id), a copy constructor, an assignment
 *   operator, ToString() and ID().
 * Changes:
 *   Non-virtual Print() function added.
 */

#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <string>

namespace Dave::CAD
{
    class Shape
    {
    private:
        int m_id;
    public:
        Shape();
        Shape(const Shape& source);
        virtual void Draw() const = 0; // pure virtual function with no body
        void Print() const; // added non-virtual Print() function 
        virtual ~Shape(); // virtual destructor ensures derived class destructors are called correctly
        Shape& operator = (const Shape& source);

        virtual std::string ToString() const; // virtual: the Object type will determine which ToString() is called at runtime
        int ID() const;
    };
}

#endif
