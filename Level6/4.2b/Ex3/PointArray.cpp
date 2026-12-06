/*
 * Objective: Implementation of the PointArray class.
 */

#include "PointArray.hpp"

namespace Dave::Containers {

    PointArray::PointArray() : Array<CAD::Point>() {} // default constructor
    PointArray::PointArray(int size) : Array<CAD::Point>(size) {} // constructor with size
    PointArray::PointArray(const PointArray& other) : Array<CAD::Point>(other) {} // copy constructor
    PointArray& PointArray::operator=(const PointArray& other) {
        Array<CAD::Point>::operator=(other);
        return *this;
    } // assignment operator
    PointArray::~PointArray() {} // destructor

    double PointArray::Length() const { // computes the total length of the path through all the points
    double totalLength = 0.0; // initialize total length to 0
    for (int i = 1; i < Size(); ++i) {
        totalLength += (*this)[i-1].Distance((*this)[i]);
    }
    return totalLength;
}
} // namespace Dave::Containers
