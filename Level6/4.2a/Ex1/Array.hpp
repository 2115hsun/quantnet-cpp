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

} 
// Without the link TestArray.cpp can't see the function bodies. Including the .cpp allow the TestArray.cpp to build the Array<Point> itself. 
// In Array.cpp, its first few lines have already defined ARRAY_CPP, so when the header reached #ifndef ARRAY_CPP again, it skips it. 
// Without this guard, Array.cpp would pull itself again and lead to a redefinition error.

#ifndef ARRAY_CPP // added per homework pdf's Tip
#include "Array.cpp"
#endif

#endif