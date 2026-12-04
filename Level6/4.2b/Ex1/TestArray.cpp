/*
 * Objective: Testing whether the DefaultSize function works correctly for different Array types.
 */

#include <iostream>
#include "Shape.hpp"
#include "Point.hpp"
#include "Array.hpp"
#include "ArrayException.hpp"

int main()
{
    using namespace Dave::CAD;
    using namespace Dave::Containers;

    try {
      
        Array<int> intArray1; 
        Array<int> intArray2; 
        Array<double> doubleArray; 
        
        std::cout<<intArray1.DefaultSize()<<std::endl; 
        std::cout<<intArray2.DefaultSize()<<std::endl; 
        std::cout<<doubleArray.DefaultSize()<<std::endl; 
        
        intArray1.DefaultSize(15); 

        std::cout<<intArray1.DefaultSize()<<std::endl; // Should print 15 due to intArray1 and intArray2 are both Array<int> and share the m_defaultSize
        std::cout<<intArray2.DefaultSize()<<std::endl; // Should print 15 due to intArray1 and intArray2 are both Array<int> and share the m_defaultSize
        std::cout<<doubleArray.DefaultSize()<<std::endl; // Should print 10 due to Array<double> having its own default size

    }
    catch (const Dave::Containers::ArrayException& ex) {
        std::cerr << "Array exception: " << ex.GetMessage() << std::endl;
    }

    return 0;
    }

 
