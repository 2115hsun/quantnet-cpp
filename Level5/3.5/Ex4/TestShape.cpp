/*
 * Objective: Test the creation and drawing of various shapes using polymorphism.
 * Changes:   Replaced the destructor test with an array of 10 shapes that are
 *            drawn and then deleted
 */

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

int main()
{
    using namespace Dave::CAD;
    Shape* shapes[10];

// First Draw() in Shape had an empty body (a generic shape has nothing to draw).
// Now it is pure virtual (=0): no body is provided. 
// and every derived class must provide its own Draw(). 

    shapes[0] = new Point(7, 7); // If compiled with shapes[0] = new Shape; this would fail due to error: invalid new-expression of abstract class type 'Shape'. 
    // Shape has a pure virtual Draw(), so it can't be instantiated
    shapes[1] = new Point;
    shapes[2] = new Line; 
    shapes[3] = new Circle;
    shapes[4] = new Line(Point(0, 0), Point(1, 1));
    shapes[5] = new Circle(Point(0, 0), 5);
    shapes[6] = new Point(2, 3);
    shapes[7] = new Line(Point(1, 2), Point(3, 4));
    shapes[8] = new Circle(Point(1, 1), 2);
    shapes[9] = new Point(5, 5);

    for (int i = 0; i < 10; ++i) {
        shapes[i]->Draw(); // Call the Draw function for each shape
    }

    for (int i = 0; i < 10; ++i) {
        delete shapes[i];
    }

    return 0;
}
