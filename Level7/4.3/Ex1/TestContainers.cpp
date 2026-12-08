/*
 * Objective: Practice with STL containers: a list of doubles (front() and back()),
 *            a vector of doubles (index operator, growing it) and a map from
 *            strings to doubles (square bracket operator).
 */

#include <iostream>
#include <list>
#include <vector>
#include <map>
#include <string>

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

    // printing the contents and properties of the containers
    std::cout << "List front: " << myList.front() << ", back: " << myList.back() << std::endl;
    std::cout << "Vector [0]: " << myVector[0] << ", last: " << myVector[myVector.size() - 1] << std::endl; // accessing the first size check of the vector 
    std::cout << "Map size before:" << myMap.size() << std::endl; 
    std::cout << "Map d (never added): " << myMap["d"] << std::endl; // accessing a key that was never added will insert it with a default value (0.0 for double)
    std::cout << "Map size after:" << myMap.size() << std::endl;

    return 0;
}
