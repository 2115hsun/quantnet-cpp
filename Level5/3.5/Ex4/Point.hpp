/*
 * Objective: Declaration of the Point class (2D point: coordinates, distances,
 *            operators).
 * Changes:   Added Draw()
 */

#ifndef POINT_HPP
#define POINT_HPP
#include <ostream>
#include "Shape.hpp"

#include <string>

namespace Dave::CAD {
class Point : public Shape
{
private:
    double m_x; // x coordinate
    double m_y; // y coordinate

public:
    Point(); // Default constructor
    explicit Point(double value); // Constructor that accepts one double as an argument 
    // if using explicit Point (double value) without changing in main, we will get an error "TestPoint.cpp:89:12: error: no match for 'operator==' (operand types are 'Point' and 'double')"
    Point(double x, double y); // Constructor with x and y
    Point(const Point& p); // Copy constructor
    void Draw() const override; // Override the virtual Draw function from Shape
    ~Point(); // Destructor

    // Default inline setters, defined right here in the class
    void X(double x) { m_x = x; } // Setter for x
    void Y(double y) { m_y = y; } // Setter for y

    // Normal inline getters, defined below the class
    double X() const; // Getter for x
    double Y() const; // Getter for y

    // Everything else is still in Point.cpp
    std::string ToString() const; // Text description of the point
    double Distance() const; // Distance to (0, 0)
    double Distance(const Point& p) const; // Distance to another point

    // Operators
    Point operator - () const; // Negate the coordinates
    Point operator * (double factor) const; // Scale the coordinates
    Point operator + (const Point& p) const; // Add coordinates
    bool operator == (const Point& p) const; // Equally compare operator
    Point& operator = (const Point& source); // Assignment operator
    Point& operator *= (double factor); // Scale the coordinates & assign

    // Friend declaration for the output stream operator
    friend std::ostream& operator << (std::ostream& os, const Point& p); // Send to ostream; friend so it can read m_x and m_y

};

inline double Point::X() const // Getter for x
{
    return m_x;
}

inline double Point::Y() const // Getter for y
{
    return m_y;
}
} // namespace Dave::CAD
#endif
