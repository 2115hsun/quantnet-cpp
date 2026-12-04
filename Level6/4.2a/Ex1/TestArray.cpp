/*
 * Objective: Tests the templated Array class by creating an Array<Point> and performing various operations on it.
 */

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Array.hpp"
#include "ArrayException.hpp"

int main()
{
    using namespace Dave::CAD;
    using namespace Dave::Containers;

    try {
        // Create an Array<Point> with 3 elements
        Array<Point> points(3);
        points.SetElement(0, Point(1, 2));
        points.SetElement(1, Point(3, 4));
        points.SetElement(2, Point(5, 6));
        // Print every element 
        for (int i = 0; i < points.Size(); ++i) {
            std::cout << points[i] << std::endl;
        }
        // Out-of-bounds test
        std::cout << points[5] << std::endl; // Purposely accessing out-of-bounds index to trigger exception
    } catch (const ArrayException& ex) {
        std::cout << "Error: " << ex.GetMessage() << std::endl;
    }

    // The program continues normally after handling the exception
    std::cout << "Program continues normally after handling the exception" << std::endl;

    return 0;
}
