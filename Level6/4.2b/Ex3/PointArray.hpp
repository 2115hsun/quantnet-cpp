/*
 * Objective: Declaration of the PointArray class (an Array of Points with a
 *            Length() function, using concrete inheritance).
 */

#ifndef POINTARRAY_HPP
#define POINTARRAY_HPP

#include "Array.hpp"
#include "Point.hpp"

namespace Dave::Containers {
class PointArray : public Array<CAD::Point>
{
public:
    PointArray(); // default constructor
    PointArray(int size); // constructor with size
    PointArray(const PointArray& other); // copy constructor
    PointArray& operator=(const PointArray& other); // assignment operator
    double Length() const; // computes the total length of the path through all the points
    ~PointArray(); // destructor
};
} // namespace Dave::Containers

#endif
