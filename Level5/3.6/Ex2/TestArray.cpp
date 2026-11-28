/*
 * Objective:
 *   Test program that accesses an out-of-bounds element and catches the thrown 
 *   OutOfBoundsException. 
 * Changes:
 *   Updated to catch ArrayException instead of int for out-of-bounds access.
 */

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Array.hpp"
#include "ArrayException.hpp"

int main()
{
    using namespace Dave::Containers;

    // Array arr(3);
    // std::cout << arr[5] << std::endl; // Purposely accessing out-of-bounds index to trigger exception
    // std::cout << "After the bad access" << std::endl;

    // The above segment does not print the exception because there is no handler and the program will call std::terminate()
    // Now we will add a try/catch block to handle the exception

    try {
        Array arr(3);
        std::cout << arr[5] << std::endl; // Purposely accessing out-of-bounds index to trigger exception
    } catch (const ArrayException& ex) {
        std::cout << "Error: " << ex.GetMessage() << std::endl;
    }

    // The program continues normally after handling the exception
    std::cout << "Program continues normally after handling the exception" << std::endl;

    return 0;
}
