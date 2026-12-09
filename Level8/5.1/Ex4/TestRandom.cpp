/*
 * Objective: Simulates dice throws with a Mersenne Twister and a uniform [1, 6]
 *            distribution, and prints how often each outcome came up.
 */

#include <iostream>
#include <map>
#include <ctime>
#include <boost/random.hpp>

int main()
{
    // Throwing dice. 
    // Mersenne Twister. 
    boost::random::mt19937 myRng;         
    // Set the seed. 
    myRng.seed(static_cast<boost::uint32_t> (std::time(0)));  
    // Uniform in range [1,6] 
    boost::random::uniform_int_distribution<int> six(1,6); 

    // Ask for user input before starting the simulation
    long trials;
    std::cout << "Enter the number of trials: ";
    std::cin >> trials;

    // Map to store the frequency of each outcome
    std::map<int, long> statistics;
    int outcome;

    std::cout << "Simulating dice throws..." << std::endl;
    for (int i = 0; i < trials; ++i)
    {
        outcome = six(myRng);
        ++statistics[outcome];
    }

    std::map<int, long>::const_iterator it;
    for (it = statistics.begin(); it != statistics.end(); ++it)
    {
        double percentage = static_cast<double>(it->second) / trials * 100;
        std::cout << "Outcome " << it->first << ": " << it->second << " times (" << percentage << "%)" << std::endl;
    }
    return 0;
}

