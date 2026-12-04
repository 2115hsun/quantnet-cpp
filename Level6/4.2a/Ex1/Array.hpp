/*
 * Objective: Using Templated Array Class to store elements of any type dynamically
 * Changes: Converted Array from storing Points to a template of type T
 */

#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <string>
//#include "Point.hpp" Generic Array can store any type, so Point is not required here

namespace Dave::Containers {
template <typename T>
class Array
{
private:
    T* m_data; // Dynamic C array of elements of type T
    int m_size; // Number of elements

public:
    Array(); // Default constructor
    Array(int size); // Size elements 
    Array(const Array<T>& other); // Copy constructor
    ~Array(); // Destructor

    Array<T>& operator=(const Array<T>& other); // Assignment operator

    int Size() const; // Get the size of the array
    void SetElement(int index, const T& p); // Throws if index is out of bounds
    T& GetElement(int index); // Throws if index is out of bounds

    T& operator[](int index); // Access element by index
    const T& operator[](int index) const; // Access element by index (const version)
};

} // namespace Dave::Containers

#endif
