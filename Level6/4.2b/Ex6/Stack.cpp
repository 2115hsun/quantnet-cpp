/*
 * Objective: Implementation of the Stack template class.
 * Changes: Size is now a template parameter `size` instead of being passed to the constructor.
 */

#ifndef STACK_CPP
#define STACK_CPP

#include "Stack.hpp"
#include "StackException.hpp" 
#include "ArrayException.hpp" 

namespace Dave::Containers {
template <typename T, int size>
Stack<T, size>::Stack() // Default constructor
    : m_array(size), m_current(0) {}

template <typename T, int size>
Stack<T, size>::Stack(const Stack<T, size>& other) // Copy constructor
    : m_array(other.m_array), m_current(other.m_current) {}

template <typename T, int size>
Stack<T, size>& Stack<T, size>::operator=(const Stack<T, size>& other) // Assignment operator
{
    if (this != &other)
    {
        m_array = other.m_array;
        m_current = other.m_current;
    }
    return *this;
}

template <typename T, int size>
Stack<T, size>::~Stack() {} // Destructor

template <typename T, int size>
void Stack<T, size>::Push(const T& item)
{
    try {
        m_array[m_current] = item; // store the element at the current position
        ++m_current; // increment the current position for the next free slot
    }
    catch (const Dave::Containers::ArrayException&) // catching the base handles any Array error
    {
        throw Dave::Containers::StackFullException(m_array.Size());
    }
}

template <typename T, int size>
T Stack<T, size>::Pop()
{
    try {
        m_array[m_current - 1]; // access the element at the current position before decrementing
        --m_current; // decrement the current position to point to the last stored element
        return m_array[m_current]; // return the element at the current position
    }
    catch (const Dave::Containers::ArrayException&)
    {
        m_current = 0; // reset the current position to 0 in case of an exception
        throw Dave::Containers::StackEmptyException();
    }
}
} // namespace Dave::Containers

#endif
