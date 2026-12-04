/*
 * Objective: Declaration of the Stack template class (uses an Array to store its
 *            elements).
 * Changes:   Push() and Pop() catch the array exception and throw a stack
 *            exception instead
 */

#ifndef STACK_HPP
#define STACK_HPP

#include "Array.hpp"
#include "StackException.hpp"

namespace Dave::Containers {
template <typename T>
class Stack
{
private:
    // TODO

public:
    // TODO
};
} // namespace Dave::Containers

#ifndef Stack_cpp // Must be the same name as in Stack.cpp
#include "Stack.cpp"
#endif

#endif
