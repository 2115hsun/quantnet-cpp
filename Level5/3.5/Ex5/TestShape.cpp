/*
 * Objective: Create a Point and a Line and print them with Shape::Print().
 * Changes:   Replaced the Draw() test with the Print() test
 */

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Line.hpp"

int main()
{
    using namespace Dave::CAD;
    Point p1(4, 8);
    Line l1(Point(0, 0), Point(3, 2));

    p1.Print(); 
    l1.Print();

// Yes, it does print the right information even when point and line do not have the Print() function
// Print() is inherited from Shape and its call to ToString() is virtual 
// so the correct ToString() for Point and Line will be called at runtime.

    return 0;
}
