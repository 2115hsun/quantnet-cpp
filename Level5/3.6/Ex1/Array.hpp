/*
 * Objective: Declaration of the Array class (a dynamic array of Points).
 * Changes:   GetElement(), SetElement() and [] throw -1 for a bad index
 */

#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <string>
#include "Point.hpp"

namespace Dave::Containers {
class Array
{
private:
    CAD::Point* m_data; // Dynamic C array of Points
    int m_size; // Number of elements

public:
    Array(); // Default constructor
    Array(int size); // Size elements 
    Array(const Array& other); // Copy constructor
    ~Array(); // Destructor

    Array& operator=(const Array& other); // Assignment operator

    int Size() const; // Get the size of the array
    void SetElement(int index, const CAD::Point& p); // Throws if index is out of bounds
    CAD::Point& GetElement(int index); // Throws if index is out of bounds

    CAD::Point& operator[](int index); // Access element by index
    const CAD::Point& operator[](int index) const; // Access element by index (const version)
};

} // namespace Dave::Containers

#endif
