/*
 * Objective: Implementation of the NumericArray template class.
 */

#ifndef NUMERICARRAY_CPP
#define NUMERICARRAY_CPP

#include "NumericArray.hpp"
#include "ArrayException.hpp"

namespace Dave::Containers {

    template <typename T> // default constructor
    NumericArray<T>::NumericArray() : Array<T>() {}

    template <typename T> // constructor with size
    NumericArray<T>::NumericArray(int size) : Array<T>(size) {}

    template <typename T> // copy constructor
    NumericArray<T>::NumericArray(const NumericArray<T>& other) : Array<T>(other) {}

    template <typename T> // assignment operator
    NumericArray<T>& NumericArray<T>::operator=(const NumericArray<T>& other) {
        Array<T>::operator=(other);
        return *this;
    }

    template <typename T> // scalar multiplication operator
    NumericArray<T> NumericArray<T>::operator*(double factor) const {
        NumericArray<T> result(this->Size());
        for (int i = 0; i < this->Size(); ++i) {
            result[i] = (*this)[i] * factor; 
        }
        return result;
    }

    template <typename T> // addition operator
    NumericArray<T> NumericArray<T>::operator+(const NumericArray<T>& other) const {
        if (this->Size() != other.Size()) {
            throw SizeMismatchException(this->Size(), other.Size()); // check for size mismatch
        }
        NumericArray<T> result(this->Size());
        for (int i = 0; i < this->Size(); ++i) {
            result[i] = (*this)[i] + other[i]; 
        }
        return result;
    }

    template <typename T> // dot product
    T NumericArray<T>::DotProduct(const NumericArray<T>& other) const {
        if (this->Size() != other.Size()) {
            throw SizeMismatchException(this->Size(), other.Size()); // check for size mismatch
        }
        T result = T();
        for (int i = 0; i < this->Size(); ++i) {
            result += (*this)[i] * other[i]; 
        }
        return result;
    }

    template <typename T> // destructor
    NumericArray<T>::~NumericArray() {}

} // namespace Dave::Containers

#endif
