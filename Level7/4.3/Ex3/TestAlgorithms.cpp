/*
* Objective: Using std::count_if() with a global function and a function object to count elements satisfying a condition.
*/

#include <iostream>
#include <list>
#include <vector>
#include <map>
#include <string>
#include <algorithm>

bool LessThan(double x)
{
    return x < 10.0; // Check if x is less than 10.0
}

class LessThanFunctor
{
public:
    LessThanFunctor(double value) : m_value(value) {} // Constructor to initialize the threshold value
    bool operator()(double x) const // Overloaded function call operator to check if x is less than the threshold value
    {
        return x < m_value;
    }
private:
    double m_value; // Threshold value to compare against
};

int main()
{
    std::vector<double> myVector;
    myVector.push_back(9.8);
    myVector.push_back(8.8);
    myVector.push_back(10.5);

    std::cout << "Number of elements less than 10: " << std::count_if(myVector.begin(), myVector.end(), LessThan) << std::endl;
    std::cout << "Number of elements less than 10 using functor: " << std::count_if(myVector.begin(), myVector.end(), LessThanFunctor(10.0)) << std::endl;
    std::cout << "Number of elements less than 9 using functor: " << std::count_if(myVector.begin(), myVector.end(), LessThanFunctor(9.0)) << std::endl; 
    // Function object can check for different threshold values without changing the function itself, making it more flexible than a global function. 

    return 0;
}

