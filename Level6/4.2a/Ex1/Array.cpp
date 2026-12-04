/*
 * Objective: Implementation of the Array class.
 * Changes:   Converted to a template: every function is now a template of type T and a member of Array<T>
 */
#ifndef ARRAY_CPP
#define ARRAY_CPP

#include "Array.hpp"
#include "ArrayException.hpp"

namespace Dave::Containers {
template <typename T> 
// Default constructor: 10 default elements of type T on the heap 
Array<T>::Array(): m_data(new T[10]), m_size(10) {} 

template <typename T>
// Constructor with specified size: 'size' default elements of type T on the heap 
Array<T>::Array(int size): m_data(new T[size]), m_size(size) {}

template <typename T>
// Copy constructor 
Array<T>::Array(const Array<T>& other): m_data(new T[other.m_size]), m_size(other.m_size) {
    for (int i = 0; i < m_size; ++i) {
        m_data[i] = other.m_data[i];
    }
}

template <typename T>
// Destructor: delete the dynamic array of elements of type T
Array<T>::~Array() {
    delete[] m_data;
}

template <typename T>
int Array<T>::Size() const {
    return m_size;
}
template <typename T>
// --------------- Assignment -----------------
Array<T>& Array<T>::operator = (const Array<T>& source) {
    if (this == &source) { // comparing addresses to check for self-assignment
        return *this; 
    }
    delete[] m_data; // free the old memory 
    m_size = source.m_size; // update the size to match the source array
    m_data = new T[m_size];
    for (int i = 0; i < m_size; ++i) {
        m_data[i] = source.m_data[i];
    }
    return *this;
}

template <typename T>
// -------------- Element access -----------------
void Array<T>::SetElement(int index, const T& value) {
    if (index >= 0 && index < m_size) {
        m_data[index] = value;
    } else {
        throw Dave::Containers::OutOfBoundsException(index); // out of bounds: report error to caller
    }
}
template <typename T>
T& Array<T>::GetElement(int index) {
    if (index >= 0 && index < m_size) {
        return m_data[index];
    }
    throw Dave::Containers::OutOfBoundsException(index); // out of bounds: report error to caller
}
template <typename T>
T& Array<T>::operator[](int index) {
    if (index >= 0 && index < m_size) {
        return m_data[index];
    }
    throw Dave::Containers::OutOfBoundsException(index); // out of bounds: report error to caller
}

template <typename T>
const T& Array<T>::operator[](int index) const {
    if (index >= 0 && index < m_size) {
        return m_data[index];
    }
    throw Dave::Containers::OutOfBoundsException(index); // out of bounds: report error to caller
}


} // namespace Dave::Containers

#endif // ARRAY_CPP
