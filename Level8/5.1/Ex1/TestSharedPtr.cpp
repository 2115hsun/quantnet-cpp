/*
 * Objective: Fills an Array of boost::shared_ptr<Shape> with different shapes,
 *            prints them, and checks that the shapes are deleted automatically.
 */

#include <iostream>
#include <boost/shared_ptr.hpp>
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"
#include "Array.hpp"
#include "Shape.hpp"

typedef boost::shared_ptr<Dave::CAD::Shape> ShapePtr;
typedef Dave::Containers::Array<ShapePtr> ShapeArray;

int main()
{
    {
        ShapeArray shapes(3);
        shapes[0] = ShapePtr(new Dave::CAD::Point(1.0, 2.0));
        shapes[1] = ShapePtr(new Dave::CAD::Line(Dave::CAD::Point(0.0, 0.0), Dave::CAD::Point(1.0, 1.0)));
        shapes[2] = ShapePtr(new Dave::CAD::Circle(Dave::CAD::Point(0.0, 0.0), 5.0));

        for (int i = 0; i < shapes.Size(); ++i)
        {
            shapes[i]->Print();
        }
    } // End of block for shapes, they should be destroyed here
    // Shape's destructor need to be virtual even though shared_ptr does the delete, because 
    // we are storing derived class objects (Point, Line, Circle) in a base class pointer (ShapePtr).

    std::cout << "End of block: all shapes should be destroyed automatically." << std::endl;

    return 0;
}
