/*
 * Objective: Test program for the Shape hierarchy, with the code from the
 *            assignment and my answers to its questions.
 */

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

int main()
{
    using namespace Dave::CAD;
    Shape s; // Create shape
    Point p(10, 20); // Create point
    Line l(Point(1, 2), Point(3, 4)); // Create line

    std::cout << s.ToString() << std::endl; // Print shape description
    std::cout << p.ToString() << std::endl; // Print point description
    std::cout << l.ToString() << std::endl; // Print line description

    std::cout << "Shape ID: " << s.ID() << std::endl; // ID of the shape
    std::cout << "Point ID: " << p.ID() << std::endl; // ID of the point, yes it does work. ID() is inherited from Shape
    std::cout << "Line ID: " << l.ID() << std::endl; // ID of the line, yes it does work too.

    Shape* sp; // Create pointer to shape variable 
    sp = &p; // Point in a shape variable. Yes, it is possible. A Point is a Shape, so a base-class pointer can point to it.
    std::cout << "Shape pointer points to: " << sp->ToString() << std::endl; // Shape pointer points to: ID: 18467

    // Create and copy Point p to new point.
    Point p2;
    p2 = p;
    std::cout << "Copied Point: " << p2 << ", ID: " << p2.ID() << std::endl; 
    std::cout << "Original ID: " << p.ID() << std::endl;  // with Shape::operator=(p) commented out in Point::operator=(), 
    // ID is not copied (15724 v. 18467) because a user-written operator= does not call the base version automatically.
    // Without Shape::operator=(p) commented out, ID is copied and match the original. 
    return 0; 
}
