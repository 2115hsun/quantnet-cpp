/*
 * Objective: Deletes a Shape, a Point and a Line through Shape* pointers to see
 *            which destructors run.
 * Changes:   Replaced the earlier tests with the Shape* destructor test
 */

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

int main()
{
    using namespace Dave::CAD;
    Shape* shapes[3];
    shapes[0] = new Shape; // Create a new Shape object
    shapes[1] = new Point; // Create a new Point object
    shapes[2] = new Line; // Create a new Line object

    for (int i = 0; i < 3; ++i) {
        delete shapes[i]; // Delete the dynamically allocated object
    }
}
