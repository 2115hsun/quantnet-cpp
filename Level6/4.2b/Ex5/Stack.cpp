/*
 * Objective: Implementation of the Stack template class.
 */

#ifndef STACK_CPP
#define STACK_CPP

#include "Stack.hpp"
#include "StackException.hpp" 
#include "ArrayException.hpp" 

namespace Dave::Containers {
template <typename T>
Stack<T>::Stack() // Default constructor
    : m_array(), m_current(0) {}

template <typename T>
Stack<T>::Stack(int size) // Constructor with size parameter
    : m_array(size), m_current(0) {}

template <typename T>
Stack<T>::Stack(const Stack<T>& other) // Copy constructor
    : m_array(other.m_array), m_current(other.m_current) {}

template <typename T>
Stack<T>& Stack<T>::operator=(const Stack<T>& other) // Assignment operator
{
    if (this != &other)
    {
        m_array = other.m_array;
        m_current = other.m_current;
    }
    return *this;
}

template <typename T>
Stack<T>::~Stack() {} // Destructor

template <typename T>
void Stack<T>::Push(const T& item)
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

template <typename T>
T Stack<T>::Pop()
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
