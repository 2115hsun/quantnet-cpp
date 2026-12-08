/*
 * Objective: Test program that calls Sum() on the list, vector and map from
 *            Exercise 1, and on a range between two iterators.
 * Changes:   Added the Sum() calls for each container
 */

#include <iostream>
#include <list>
#include <vector>
#include <map>
#include <string>

template <typename T>
double Sum(const T& container)
{
    double sum = 0.0;
    typename T::const_iterator end = container.end();
    for ( typename T::const_iterator it = container.begin(); it != end; ++it){
        sum += *it;
    }
    return sum;
}

template <typename Key>
double Sum(const std::map<Key, double>& m)
{
    double sum = 0.0;
    for (typename std::map<Key, double>::const_iterator it = m.begin(); it != m.end(); ++it){
        sum += it->second;
    }
    return sum;
}

template <typename Iterator>
double Sum(Iterator begin, Iterator end)
{
    double sum = 0.0;
    for (Iterator it = begin; it != end; ++it){
        sum += *it;
    }
    return sum;
}

int main()
{
    std::list<double> myList; // list of doubles
    std::vector<double> myVector; // vector of doubles
    std::map<std::string, double> myMap; // map from strings to doubles

    myList.push_back(1.1); 
    myList.push_back(2.2);
    myList.push_front(0.0); // add 0.0 to the front of the list

    myVector.push_back(4.4);
    myVector.push_back(5.5);
    myVector.push_back(6.6);
    std::cout << "My vector size before growth: " << myVector.size() << std::endl; // get the size of the vector
    myVector.push_back(7.7); // add another element to the vector
    myVector.push_back(8.8); // add another element to the vector
    myVector[4] = 10.0;
    std::cout << "My vector size after growth: " << myVector.size() << std::endl; // get the size again to show growth 

    myMap["a"] = 7.7;
    myMap["b"] = 8.8;
    myMap["c"] = 9.9;

    std::cout << "Sum of list: " << Sum(myList) << std::endl;
    std::cout << "Sum of vector: " << Sum(myVector) << std::endl;
    std::cout << "Sum of map: " << Sum(myMap) << std::endl; 
    // You cannot add std::pair<const std::string, double> to a double, so Sum() does not work for maps directly.
    // *it for a map is a std::pair<const std::string, double>, so the added it->second is the value we want to sum.

    std::cout << "Sum of list using iterators: " << Sum(myList.begin(), myList.end()) << std::endl;
    std::cout << "Sum of vector using iterators: " << Sum(myVector.begin(), myVector.end()) << std::endl;
    std::cout << "Sum of first 3 vector elements: " << Sum(myVector.begin(), myVector.begin() + 3) << std::endl;


    return 0;
}
