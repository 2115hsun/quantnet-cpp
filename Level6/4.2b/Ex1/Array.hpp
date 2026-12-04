/*
 * Objective: Declaration of the Array template class (a dynamic array of Ts).
 * Changes:   Added a static default size with a getter and a setter, used by the
 *            default constructor
 */

#ifndef ARRAY_HPP
#define ARRAY_HPP

#include "ArrayException.hpp"

namespace Dave::Containers {
template <typename T>
class Array
{
private:
    // TODO

public:
    // TODO
};
} // namespace Dave::Containers

#ifndef Array_cpp // Must be the same name as in Array.cpp
#include "Array.cpp"
#endif

#endif
