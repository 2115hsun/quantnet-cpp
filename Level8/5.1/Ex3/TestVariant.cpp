/*
 * Objective: Asks the user which shape to create and returns it as a ShapeType
 *            variant, prints it, tries boost::get<Line>(), and moves the shape
 *            with the ShapeVisitor.
 */

#include <iostream>
#include <boost/variant.hpp>
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

using namespace Dave::CAD;
typedef boost::variant<Point, Line, Circle> ShapeType;

// Ask the user which shape to create and return it as a ShapeType variant
ShapeType CreateShape()
{
    int choice;
    std::cout << "Enter shape type (1: Point, 2: Line, 3: Circle): ";
    std::cin >> choice;

    switch (choice)
    {
    case 1: // Create a point
        return Point(1, 2);
    case 2: // Create a line
        return Line(Point(0, 0), Point(3, 4));
    case 3: // Create a circle
        return Circle(Point(0, 0), 5);
    default:
        std::cerr << "Invalid choice, defaulting to Point." << std::endl;
        return Point(1, 2);
    }
}

class ShapeVisitor : public boost::static_visitor<>
{
private:
    double m_dx;
    double m_dy;
public:
    ShapeVisitor(double dx, double dy) : m_dx(dx), m_dy(dy) {}

    void operator()(Point& p) const // Visit a point
    {
        p.X(p.X() + m_dx); 
        p.Y(p.Y() + m_dy);
    }
    
    void operator()(Line& l) const // Visit a line
    {
        l.P1(Point(l.P1().X() + m_dx, l.P1().Y() + m_dy)); // move start
        l.P2(Point(l.P2().X() + m_dx, l.P2().Y() + m_dy)); // move end
    }

    void operator()(Circle& c) const // Visit a circle
    {
        c.CentrePoint(Point(c.CentrePoint().X() + m_dx, c.CentrePoint().Y() + m_dy)); // move center
    }
};


int main()
{
    ShapeType shape = CreateShape();
    std::cout << "Shape created successfully:" << shape << std::endl;

    try // Try to get a Line from the variant; throws boost::bad_get if the variant does not hold a Line
    {
        Line l = boost::get<Line>(shape);
        std::cout << "Line extracted successfully: " << l << std::endl;
    }
    catch (const boost::bad_get& e)
    {
        std::cerr << "Failed to extract Line: " << e.what() << std::endl;
    }

    ShapeVisitor visitor(4, 10); // Move shapes by (4, 10)
    boost::apply_visitor(visitor, shape);
    std::cout << "Shape moved successfully: " << shape << std::endl;

    return 0;
}
