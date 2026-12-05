/*
 * Objective: Declaration of the NumericArray template class (an Array with numeric
 *            operations, using generic inheritance).
 */

#ifndef NUMERICARRAY_HPP
#define NUMERICARRAY_HPP

#include "Array.hpp"

namespace Dave::Containers {
template <typename T>
class NumericArray: public Array<T>
{

public:
    NumericArray();
    NumericArray(int size);
    NumericArray(const NumericArray<T>& other);
    NumericArray<T>& operator=(const NumericArray<T>& other); // assignment operator
    NumericArray<T> operator *(double factor) const; // scales every element by a factor 
    NumericArray<T> operator +(const NumericArray<T>& other) const; // adds another NumericArray element-wise
    T DotProduct (const NumericArray<T>& other) const; // takes another NumericArray and computes the dot product element-wise
    ~NumericArray();

};
} // namespace Dave::Containers

#ifndef NUMERICARRAY_CPP // Must be the same name as in NumericArray.cpp
#include "NumericArray.cpp"
#endif

#endif
