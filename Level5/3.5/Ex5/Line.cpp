/*
 * Objective:
 *   Assign in the body instead of using the colon syntax
 * Changes:
 *   destructor prints, to test virtual destructors behavior.
 */

#include "Line.hpp"
#include <sstream>
#include <iostream>
#include "Shape.hpp"

namespace Dave::CAD {   
// Constructors and destructor. The default one puts both points at (0, 0)
Line::Line() : Shape(), m_p1(0, 0), m_p2(0, 0) {}

Line::Line(const Point& p1, const Point& p2) : Shape(), m_p1(p1), m_p2(p2) {}

// Default constructor: assigns both points to (0, 0) in the body
// Line::Line()
// {
//     m_p1 = Point(0, 0);
//     m_p2 = Point(0, 0);
// }

Line::Line(const Line& l) : Shape(l), m_p1(l.m_p1), m_p2(l.m_p2) {}

Line::~Line()
{
    std::cout << "Line destructor called" << std::endl;
}

// Getters. They return a const reference so the point isn't copied
const Point& Line::P1() const
{
    return m_p1;
}

const Point& Line::P2() const
{
    return m_p2;
}

// Setters
void Line::P1(const Point& p1)
{
    m_p1 = p1;
}

void Line::P2(const Point& p2)
{
    m_p2 = p2;
}
    
// Draw: prints the line's start and end points
void Line::Draw() const
{
    std::cout << "Drawing Line from " << m_p1 << " to " << m_p2 << std::endl;
}

std::string Line::ToString() const
{
    std::string s = Shape::ToString();
    std::ostringstream oss;
    oss << s << " Line from " << P1().ToString() << " to " << P2().ToString();
    return oss.str();
}

// Delegation: the length is just the distance between the two points
double Line::Length() const
{
    return P1().Distance(P2());
}

// ------------------Operators----------------------
Line& Line::operator = (const Line& source)
{
    // Check for self-assignment
    if (this == &source) {
        return *this; // Return the current object unchanged
    }

    Shape::operator=(source);

    // Copy the points from the source line
    m_p1 = source.m_p1;
    m_p2 = source.m_p2;

    return *this; // Return the current object
}

// Global operator<< for Line
std::ostream& operator << (std::ostream& os, const Line& l)
{
    os << "Line from " << l.m_p1 << " to " << l.m_p2;
    return os;
}
} // namespace Dave::CAD
