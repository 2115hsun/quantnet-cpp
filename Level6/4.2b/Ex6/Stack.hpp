/*
 * Objective: Declaration of the Stack template class (uses an Array to store its
 *            elements).
 * Changes: Size is now a template parameter `size` instead of being passed to the constructor.
 */

#ifndef STACK_HPP
#define STACK_HPP

#include "Array.hpp"

namespace Dave::Containers {
template <typename T, int size>
class Stack
{
private:
    Array<T> m_array; // underlying array to store stack elements
    int m_current; // index of the next free slot in the stack

public:
    // 4 special member functions: default constructor, copy constructor, assignment operator, destructor
    Stack();
    Stack(const Stack<T, size>& other);
    Stack<T, size>& operator=(const Stack<T, size>& other);
    ~Stack();

    void Push(const T& item); // Store the element at the current position in the embedded array. 
    T Pop(); // Not void, it decrements the current position and then returns the element at that position. 

   
};
} // namespace Dave::Containers

#ifndef STACK_CPP // Must be the same name as in Stack.cpp
#include "Stack.cpp"
#endif

#endif
