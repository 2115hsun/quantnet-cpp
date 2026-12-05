/*
 * Objective: Test program for NumericArray: scaling, adding and the dot product, and
 *            my answers on which types work as T.
 */

#include <iostream>
#include "Point.hpp"
#include "NumericArray.hpp"
#include "ArrayException.hpp"
template <typename T>
void Print(const Dave::Containers::NumericArray<T>& arr)
{
    for (int i = 0; i < arr.Size(); ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}
int main()
{
    using namespace Dave::CAD;
    using namespace Dave::Containers;

    NumericArray<int> intArray1(3);
    NumericArray<int> intArray2(3);
    NumericArray<double> doubleArray1(3);
    NumericArray<double> doubleArray2(3);

    for (int i = 0; i < 3; ++i) {
        intArray1[i] = i+1;
    }
    for (int i = 0; i < 3; ++i) {
        intArray2[i] = (i+1) * 2;
    }
    for (int i = 0; i < 3; ++i) {
        doubleArray1[i] = i + 0.5;
    }
    for (int i = 0; i < 3; ++i) {
        doubleArray2[i] = (i + 1) * 1.5;
    }

    // Test scaling
    NumericArray<int> intArrayScaled = intArray1 * 2;
    std::cout << "intArrayScaled: ";
    Print(intArrayScaled);
    NumericArray<double> doubleArrayScaled = doubleArray1 * 2.0;
    std::cout << "doubleArrayScaled: ";
    Print(doubleArrayScaled);

    // Test addition
    NumericArray<int> intArraySum = intArray1 + intArray2;
    std::cout << "intArraySum: ";
    Print(intArraySum);
    NumericArray<double> doubleArraySum = doubleArray1 + doubleArray2;
    std::cout << "doubleArraySum: ";
    Print(doubleArraySum);

    // Test dot product
    int intDotProduct = intArray1.DotProduct(intArray2);
    std::cout << "intDotProduct: " << intDotProduct << std::endl;
    double doubleDotProduct = doubleArray1.DotProduct(doubleArray2);
    std::cout << "doubleDotProduct: " << doubleDotProduct << std::endl;

    NumericArray<int> small(2); // If we try to add arrays of different sizes, it should throw an exception.
    try {
        NumericArray<int> result = small + NumericArray<int>(3); // size 3 and 2
        std::cout << "This should not be printed." << std::endl;
    }
    catch (const ArrayException& ex) {
        std::cout << "Caught SizeMismatchException: " << ex.GetMessage() << std::endl;
    }

    //NumericArray<Point> pointArray(2);
    // NumericArray<Point> p1 = pointArray * 2; // Test scaling with Point type
    // NumericArray<Point> p2 = pointArray + pointArray; // Test addition with Point type
    // pointArray.DotProduct(pointArray); // Test dot product with Point type

    //The 5 assumptions I made about the type used as template argument is T*double for scaling, T + T for adding, 
    // T*T as dot product, += as running sum and default construct T() and new T[size]. 

    // Yes, you can create a numeric array with Point objects and use the operations Point supports, 
    // such as addition and scalar multiplication.
    // DotProduct multiplies two elemnts (*this)[i] * other[i]; which may not be defined for Point objects.
    // Point only has Point * double, so the compiler gives no match for 'operator*' with two Points.
    return 0;
}
