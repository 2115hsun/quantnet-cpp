/*
 * Objective: Stores people as a Person tuple (name, age, length), prints them with
 *            a print function, and increments one person's age with get<T>().
 */

#include <iostream>
#include <string>
#include <boost/tuple/tuple.hpp>

typedef boost::tuple<std::string, int, double> Person;

void PrintPerson(const Person& person) // Creating a function to print the details of a Person tuple
{
    std::cout << person.get<0>() << ", " << person.get<1>() << ", " << person.get<2>() << std::endl;
}

int main()
{
    // Create a Person tuple
    Person person1("Alice", 30, 1.65);
    Person person2("Bob", 25, 1.75);

    // Print the persons
    PrintPerson(person1);
    PrintPerson(person2);

    // Increment age of person1
    person1.get<1>() += 1;

    std::cout << "After incrementing age of Person 1:" << std::endl;
    PrintPerson(person1);
    PrintPerson(person2);

    return 0;
}
