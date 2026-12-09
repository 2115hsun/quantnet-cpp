/*
 * Objective: Using Templated Array Class to store elements of any type dynamically
 * Changes: Add a static int to Array for the default size, plus two static functions. 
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
    static int m_defaultSize; // Default size for the array
    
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
    
    static int DefaultSize(); // Get the default size of the array
    static void DefaultSize(int size); // Set the default size of the array

};

} 

#ifndef ARRAY_CPP // added per homework pdf's Tip
#include "Array.cpp"
#endif

#endif