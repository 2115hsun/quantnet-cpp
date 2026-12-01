/*
 * Objective: Test program for the colon syntax. I create Line l; and count the
 *            Point constructor, destructor and assignment calls before and after
 *            switching Line to the colon syntax.
 */

#include <iostream>
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

int main()
{
    Dave::CAD::Line l;
    
    // Assignment in the body: 4 created, 2 assigned, 4 destroyed.
    // Colon syntax: 2 created, 0 assigned, 2 destroyed.
    
    return 0;

}
