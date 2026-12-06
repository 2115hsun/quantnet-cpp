/*
 * Objective: Test program for PointArray and its Length() function.
 */

#include <iostream>
#include "PointArray.hpp"

using namespace Dave::CAD;
using namespace Dave::Containers;

int main()
{
    Dave::Containers::PointArray points(3);
    points[0] = Point(0, 0);
    points[1] = Point(3, 4);
    points[2] = Point(6, 8);

    for (int i = 0; i < points.Size(); ++i) {
        std::cout << "Point " << i << ": (" << points[i].X() << ", " << points[i].Y() << ")" << std::endl;
    }
    std::cout << "Total length: " << points.Length() << std::endl; // 5 + 5 = 10

    return 0;
}
