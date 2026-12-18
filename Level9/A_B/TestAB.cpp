/*
 * Objective: Single test program for Groups A and B.
 */

#include <iostream>
#include <iomanip>
#include <cmath>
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
        // Test European call and put options with different sets of parameters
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


        // Mesh of underlying prices and corresponding call option prices
        std::vector<double> Ss = Mesh(10, 50, 1);
        std::vector<double> prices;
        EuropeanOption opt (params, OptionType::Call);

        std::cout << "Mesh prices:" << std::endl;

        for (double p : Ss)
        {
            OptionParams paramsMesh = opt.GetParams();
            paramsMesh.S = p;
            opt.SetParams(paramsMesh);
            prices.push_back(opt.Price());
        }

        std::cout << "Call price vs underlying:" << std::endl;
        for (size_t i = 0; i < Ss.size(); ++i)
        {
            std::cout << "S = " << Ss[i] << ", Call price = " << prices[i] << std::endl;
        }

        // Using MatrixPricer to compute a grid of option prices
        std::vector<std::vector<OptionParams>> grid;
        std::vector<OptionParams> Trow;
        for (double t: Mesh(0.25, 2.0, 0.25))            
        {
            OptionParams paramsMesh = params; // We cannot use opt.GetParams() because we want to vary T independently
            paramsMesh.T = t;
            Trow.push_back(paramsMesh);
        }
        grid.push_back(Trow);   

        // Using MatrixPricer to compute sigma grid 
        std::vector<OptionParams> sigmaRow;
        for (double sigma: Mesh(0.1, 0.5, 0.1))
        {
            OptionParams paramsMesh = params;
            paramsMesh.sig = sigma;
            sigmaRow.push_back(paramsMesh);
        }
        grid.push_back(sigmaRow);

        // Print the computed price grid
        std::vector<std::vector<double>> priceGrid = MatrixPricer(grid, callOption, PriceOf()); 
        for (size_t i = 0; i < priceGrid.size(); ++i)
        {
            if (i == 0)
                std::cout << "Prices varying with T:" << std::endl;
            else if (i == 1)
                std::cout << "Prices varying with sigma:" << std::endl;
            for (size_t j = 0; j < priceGrid[i].size(); ++j)
            {
                if (i == 0)
                    std::cout << "T = " << grid[i][j].T << ", ";
                else if (i == 1)
                    std::cout << "sigma = " << grid[i][j].sig << ", ";
                std::cout << "Price at grid[" << i << "][" << j << "] = " << priceGrid[i][j] << std::endl;
            }
        }

        // Test a specific params for gamma for call and put future option pricing 
        OptionParams gamma_deltaParams{105, 100, 0.5, 0.1, 0.36, 0.0};
        EuropeanOption callGammaDeltaOption(gamma_deltaParams, OptionType::Call);
        EuropeanOption putGammaDeltaOption(gamma_deltaParams, OptionType::Put);

        std::cout << "Gamma for call option: " << callGammaDeltaOption.Gamma() << std::endl;
        std::cout << "Gamma for put option: " << putGammaDeltaOption.Gamma() << std::endl;
        std::cout << "Delta for call option: " << callGammaDeltaOption.Delta() << std::endl;
        std::cout << "Delta for put option: " << putGammaDeltaOption.Delta() << std::endl;

        // Using Mesh to compute a grid of gammas and deltas for the option 
        std::vector<double> deltaSs = Mesh(10, 50, 1);
        std::vector<double> deltas;
        EuropeanOption deltaopt (gamma_deltaParams, OptionType::Call);

        std::cout << "Mesh prices:" << std::endl;

        for (double p : deltaSs)
        {
            OptionParams paramsMesh = deltaopt.GetParams();
            paramsMesh.S = p;
            deltaopt.SetParams(paramsMesh);
            deltas.push_back(deltaopt.Delta());
        }

        std::cout << "Call delta vs underlying:" << std::endl;
        for (size_t i = 0; i < deltaSs.size(); ++i)
        {
            std::cout << "S = " << deltaSs[i] << ", Call delta = " << deltas[i] << std::endl;
        }

        // clear the vector and test a new mesh value 
        deltas.clear();
        deltaSs = Mesh(60, 150, 5); // new mesh with different step size

        for (double p : deltaSs)
        {
            OptionParams paramsMesh = deltaopt.GetParams();
            paramsMesh.S = p;
            deltaopt.SetParams(paramsMesh);
            deltas.push_back(deltaopt.Delta());
        }

        std::cout << "Call delta vs underlying (new mesh):" << std::endl;
        for (size_t i = 0; i < deltaSs.size(); ++i)
        {
            std::cout << "S = " << deltaSs[i] << ", Call delta = " << deltas[i] << std::endl;
        }

        // Using MatrixPricer to compute a grid of greeks
        callGammaDeltaOption.SetParams(gamma_deltaParams);
        std::vector<std::vector<OptionParams>> greeksgrid;
        std::vector<OptionParams> Srow;
        for (double s: Mesh(60, 150, 5))            
        {
            OptionParams paramsMesh = gamma_deltaParams;
            paramsMesh.S = s;
            Srow.push_back(paramsMesh);
        }
        greeksgrid.push_back(Srow);   

        // Using MatrixPricer to compute sigma grid 
        std::vector<OptionParams> sigmaRow2;
        for (double sigma: Mesh(0.1, 0.5, 0.1))
        {
            OptionParams paramsMesh = gamma_deltaParams;
            paramsMesh.sig = sigma;
            sigmaRow2.push_back(paramsMesh);
        }
        greeksgrid.push_back(sigmaRow2);

        // Print the computed delta grid
        std::vector<std::vector<double>> deltaGrid = MatrixPricer(greeksgrid, callGammaDeltaOption, DeltaOf()); 
        std::vector<std::vector<double>> deltaFDGrid = MatrixPricer(greeksgrid, callGammaDeltaOption, DeltaFDOf(0.01)); 
        std::vector<std::vector<double>> gammaGrid = MatrixPricer(greeksgrid, callGammaDeltaOption, GammaOf()); 
        std::vector<std::vector<double>> gammaFDGrid = MatrixPricer(greeksgrid, callGammaDeltaOption, GammaFDOf(0.01)); 
        for (size_t i = 0; i < deltaGrid.size(); ++i)
        {
            if (i == 0)
                std::cout << "Delta varying with S:" << std::endl;
            else if (i == 1)
                std::cout << "Delta varying with sigma:" << std::endl;
            for (size_t j = 0; j < deltaGrid[i].size(); ++j)
            {
                if (i == 0)
                    std::cout << "S = " << greeksgrid[i][j].S << ", ";
                else if (i == 1)
                    std::cout << "sigma = " << greeksgrid[i][j].sig << ", ";
                std::cout << "Delta at grid[" << i << "][" << j << "] = " << deltaGrid[i][j] << std::endl;
            }
            std::cout << "\nA2(d): exact vs finite difference (h = 0.01)" << std::endl; 
            for (size_t j = 0; j < deltaFDGrid[i].size(); ++j)
            {
                if (i == 0)
                    std::cout << "S = " << greeksgrid[i][j].S << ", ";
                else if (i == 1)
                    std::cout << "sigma = " << greeksgrid[i][j].sig << ", ";
                std::cout << "DeltaFD= " << deltaFDGrid[i][j] << ", exact = " << deltaGrid[i][j];
                std::cout << ", difference = " << deltaFDGrid[i][j] - deltaGrid[i][j] << std::endl;
            }

        }
        for (size_t i = 0; i < gammaGrid.size(); ++i)
        {
            if (i == 0)
                std::cout << "Gammas varying with S:" << std::endl;
            else if (i == 1)
                std::cout << "Gammas varying with sigma:" << std::endl;
            for (size_t j = 0; j < gammaGrid[i].size(); ++j)
            {
                if (i == 0)
                    std::cout << "S = " << greeksgrid[i][j].S << ", ";
                else if (i == 1)
                    std::cout << "sigma = " << greeksgrid[i][j].sig << ", ";
                std::cout << "Gamma at grid[" << i << "][" << j << "] = " << gammaGrid[i][j] << std::endl;
            }
            std::cout << "\nA2(d): exact vs finite difference (h = 0.01)" << std::endl;
            for (size_t j = 0; j < gammaFDGrid[i].size(); ++j)
            {
                if (i == 0)
                    std::cout << "S = " << greeksgrid[i][j].S << ", ";
                else if (i == 1)
                    std::cout << "sigma = " << greeksgrid[i][j].sig << ", ";
                std::cout << "GammaFD= " << gammaFDGrid[i][j] << ", exact = " << gammaGrid[i][j];
                std::cout << ", difference = " << gammaFDGrid[i][j] - gammaGrid[i][j] << std::endl;
            }
        }

        // Using MatrixPricer to compute finite difference approximations of delta and gamma
        callGammaDeltaOption.SetParams(gamma_deltaParams); 
        std::cout << std::scientific << std::setprecision(6);
        double exactDelta = callGammaDeltaOption.Delta();
        double exactGamma = callGammaDeltaOption.Gamma();

        for (double h = 1.0; h >= 1e-10; h /= 10)
        {
            double dFD = callGammaDeltaOption.DeltaFD(h);
            double gFD = callGammaDeltaOption.GammaFD(h);
            std::cout << "h = " << h << ", DeltaFD = " << dFD << ", GammaFD = " << gFD << ", Delta error = " << std::abs(dFD - exactDelta) << ", Gamma error = " << std::abs(gFD - exactGamma) << std::endl;
        }
        std::cout << std::defaultfloat; 

        // Comparing

    }
    catch (const OptionException& e)
    {
        std::cerr << "Option error: " << e.GetMessage() << std::endl;
    }

    return 0;
}
