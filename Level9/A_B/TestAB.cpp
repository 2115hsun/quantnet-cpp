/*
 * Objective: Single test program for Groups A and B.
 */

#include <iostream>
#include <iomanip>
#include "OptionParams.hpp"
#include "OptionException.hpp"
#include "Option.hpp"
#include "EuropeanOption.hpp"
#include "PerpetualAmericanOption.hpp"
#include "Mesh.hpp"
#include "MatrixPricer.hpp"

using namespace Dave::Options;
int main()
{
    try 
    {
        OptionParams params{60, 65, 0.25, 0.08, 0.3, 0.08};
        EuropeanOption callOption(params, OptionType::Call);
        std::cout << std::setprecision(6)<< "Call option price: " << callOption.Price() << std::endl;
        EuropeanOption putOption(params, OptionType::Put);
        std::cout << std::setprecision(6)<< "Put option price: " << putOption.Price() << std::endl;
        callOption.ParityHolds(callOption.Price(), putOption.Price(), 1e-6);
        std::cout << std::setprecision(6)<< "Call and Put option parity holds: " << std::boolalpha << callOption.ParityHolds(callOption.Price(), putOption.Price(), 1e-6) << std::endl;

        OptionParams params2{100, 100, 1, 0, 0.2, 0.0};
        EuropeanOption callOption2(params2, OptionType::Call);
        std::cout << std::setprecision(6)<< "Call option 2 price: " << callOption2.Price() << std::endl;
        EuropeanOption putOption2(params2, OptionType::Put);
        std::cout << std::setprecision(6)<< "Put option 2 price: " << putOption2.Price() << std::endl;
        std::cout << std::setprecision(6)<< "Call and Put option 2 parity holds: " << std::boolalpha << callOption2.ParityHolds(callOption2.Price(), putOption2.Price(), 1e-6) << std::endl;

        OptionParams params3{5, 10, 1.0, 0.12, 0.5, 0.12};
        EuropeanOption callOption3(params3, OptionType::Call);
        std::cout << std::setprecision(6)<< "Call option 3 price: " << callOption3.Price() << std::endl;
        EuropeanOption putOption3(params3, OptionType::Put);
        std::cout << std::setprecision(6)<< "Put option 3 price: " << putOption3.Price() << std::endl;
        std::cout << std::setprecision(6)<< "Call and Put option 3 parity holds: " << std::boolalpha << callOption3.ParityHolds(callOption3.Price(), putOption3.Price(), 1e-6) << std::endl;

        OptionParams params4{100, 100, 30, 0.08, 0.3, 0.08};
        EuropeanOption callOption4(params4, OptionType::Call);
        std::cout << std::setprecision(6)<< "Call option 4 price: " << callOption4.Price() << std::endl;
        EuropeanOption putOption4(params4, OptionType::Put);
        std::cout << std::setprecision(6)<< "Put option 4 price: " << putOption4.Price() << std::endl;
        std::cout << std::setprecision(6)<< "Call and Put option 4 parity holds: " << std::boolalpha << callOption4.ParityHolds(callOption4.Price(), putOption4.Price(), 1e-6) << std::endl;
    }
    catch (const OptionException& e)
    {
        std::cerr << "Option error: " << e.GetMessage() << std::endl;
    }

    return 0;
}
