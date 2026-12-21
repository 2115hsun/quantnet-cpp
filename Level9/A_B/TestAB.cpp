/*
 * Objective: Test driver for Groups A, B and E. Run with A1, A2, B or E as the argument, or no argument to run all tests.
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <fstream>
#include "OptionParams.hpp"
#include "OptionException.hpp"
#include "Option.hpp"
#include "EuropeanOption.hpp"
#include "PerpetualAmericanOption.hpp"
#include "Mesh.hpp"
#include "MatrixPricer.hpp"

using namespace Dave::Options;
// A1(a)-(d): exact European prices, parity, S mesh, and matrix pricer 
void RunA1()   // batches, parity, A1(c) mesh, A1(d) matrix
{
    // A1(a) and (b): Batches 1-4. Each prints call and put prices and checks parity
    std::cout << "\n=== A1(a)/(b): Batches 1-4, prices and put-call parity ===" << std::endl;
    OptionParams params{60, 65, 0.25, 0.08, 0.3, 0.08};
    EuropeanOption callOption(params, OptionType::Call);
    std::cout << std::setprecision(6)<< "Call option price: " << callOption.Price() << std::endl;
    EuropeanOption putOption(params, OptionType::Put);
    std::cout << std::setprecision(6)<< "Put option price: " << putOption.Price() << std::endl;
    std::cout << std::setprecision(6)<< "Call and Put option parity holds: " << std::boolalpha << callOption.ParityHolds(callOption.Price(), putOption.Price(), 1e-6) << std::endl;
    std::cout << "Put via parity (from call): " << callOption.ParityPrice() << std::endl;
    std::cout << "Call via parity (from put): " << putOption.ParityPrice() << std::endl;
    std::cout << "Parity check with a wrong put (+0.01): " << std::boolalpha
          << callOption.ParityHolds(callOption.Price(), putOption.Price() + 0.01, 1e-6) << std::endl;

    OptionParams params2{100, 100, 1, 0, 0.2, 0.0};
    EuropeanOption callOption2(params2, OptionType::Call);
    std::cout << std::setprecision(6)<< "Call option 2 price: " << callOption2.Price() << std::endl;
    EuropeanOption putOption2(params2, OptionType::Put);
    std::cout << std::setprecision(6)<< "Put option 2 price: " << putOption2.Price() << std::endl;
    std::cout << std::setprecision(6)<< "Call and Put option 2 parity holds: " << std::boolalpha << callOption2.ParityHolds(callOption2.Price(), putOption2.Price(), 1e-6) << std::endl;
    std::cout << "Put via parity (from call): " << callOption2.ParityPrice() << std::endl;
    std::cout << "Call via parity (from put): " << putOption2.ParityPrice() << std::endl;
    std::cout << "Parity check with a wrong put (+0.01): " << std::boolalpha
          << callOption2.ParityHolds(callOption2.Price(), putOption2.Price() + 0.01, 1e-6) << std::endl;

    OptionParams params3{5, 10, 1.0, 0.12, 0.5, 0.12};
    EuropeanOption callOption3(params3, OptionType::Call);
    std::cout << std::setprecision(6)<< "Call option 3 price: " << callOption3.Price() << std::endl;
    EuropeanOption putOption3(params3, OptionType::Put);
    std::cout << std::setprecision(6)<< "Put option 3 price: " << putOption3.Price() << std::endl;
    std::cout << std::setprecision(6)<< "Call and Put option 3 parity holds: " << std::boolalpha << callOption3.ParityHolds(callOption3.Price(), putOption3.Price(), 1e-6) << std::endl;
    std::cout << "Put via parity (from call): " << callOption3.ParityPrice() << std::endl;
    std::cout << "Call via parity (from put): " << putOption3.ParityPrice() << std::endl;   
    std::cout << "Parity check with a wrong put (+0.01): " << std::boolalpha
          << callOption3.ParityHolds(callOption3.Price(), putOption3.Price() + 0.01, 1e-6) << std::endl;

    OptionParams params4{100, 100, 30, 0.08, 0.3, 0.08};
    EuropeanOption callOption4(params4, OptionType::Call);
    std::cout << std::setprecision(6)<< "Call option 4 price: " << callOption4.Price() << std::endl;
    EuropeanOption putOption4(params4, OptionType::Put);
    std::cout << std::setprecision(6)<< "Put option 4 price: " << putOption4.Price() << std::endl;
    std::cout << std::setprecision(6)<< "Call and Put option 4 parity holds: " << std::boolalpha << callOption4.ParityHolds(callOption4.Price(), putOption4.Price(), 1e-6) << std::endl;
    std::cout << "Put via parity (from call): " << callOption4.ParityPrice() << std::endl;
    std::cout << "Call via parity (from put): " << putOption4.ParityPrice() << std::endl;
    std::cout << "Parity check with a wrong put (+0.01): " << std::boolalpha
          << callOption4.ParityHolds(callOption4.Price(), putOption4.Price() + 0.01, 1e-6) << std::endl;

    // A1(c): call price for S=10 to 50. One option is reused and updated with SetParams
    std::vector<double> Ss = Mesh(10, 50, 1);
    std::vector<double> prices;
    EuropeanOption opt (params, OptionType::Call);

    for (double p : Ss)
    {
        OptionParams paramsMesh = opt.GetParams();
        paramsMesh.S = p;
        opt.SetParams(paramsMesh);
        prices.push_back(opt.Price());
    }

    std::cout << "\n=== A1(c): call price over S mesh (Batch 1) ===" << std::endl;
    std::cout << "Call price vs underlying:" << std::endl;
    for (size_t i = 0; i < Ss.size(); ++i)
    {
        std::cout << "S = " << Ss[i] << ", Call price = " << prices[i] << std::endl;
    }

    // A1(d): MatrixPricer for varying T and sigma. Each row is a parameter sweep. The pricer returns a grid of option prices
    std::vector<std::vector<OptionParams>> grid;
    std::vector<OptionParams> Trow;
    for (double t: Mesh(0.25, 2.0, 0.25))
    {
        OptionParams paramsMesh = params; // start from params: opt was left at S=50 from the previous mesh
        paramsMesh.T = t;
        Trow.push_back(paramsMesh);
    }
    grid.push_back(Trow);

    // A1(d): Using MatrixPricer to compute sigma grid
    std::vector<OptionParams> sigmaRow;
    for (double sigma: Mesh(0.1, 0.5, 0.1))
    {
        OptionParams paramsMesh = params;
        paramsMesh.sig = sigma;
        sigmaRow.push_back(paramsMesh);
    }
    grid.push_back(sigmaRow);

    // PriceOf() tells MatrixPricer how to compute the price for each OptionParams in the grid
    std::vector<std::vector<double>> priceGrid = MatrixPricer(grid, callOption4, PriceOf());
    std::cout << "\n=== A1(d): matrix pricer ===" << std::endl;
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

}
// A2(a)-(d): Greeks for European options
void RunA2()   
{
    // A2(a): Compute gamma and delta for a specific set of parameters for call and put options
    OptionParams gamma_deltaParams{105, 100, 0.5, 0.1, 0.36, 0.0};
    EuropeanOption callGammaDeltaOption(gamma_deltaParams, OptionType::Call);
    EuropeanOption putGammaDeltaOption(gamma_deltaParams, OptionType::Put);

    std::cout << "\n=== A2(a): exact delta and gamma ===" << std::endl;
    std::cout << "Gamma for call option: " << callGammaDeltaOption.Gamma() << std::endl;
    std::cout << "Gamma for put option: " << putGammaDeltaOption.Gamma() << std::endl;
    std::cout << "Delta for call option: " << callGammaDeltaOption.Delta() << std::endl;
    std::cout << "Delta for put option: " << putGammaDeltaOption.Delta() << std::endl;

    // A2(b): Using Mesh to compute a grid of gammas and deltas for the option
    std::vector<double> deltaSs = Mesh(10, 50, 1);
    std::vector<double> deltas;
    EuropeanOption deltaopt (gamma_deltaParams, OptionType::Call);

    for (double p : deltaSs)
    {
        OptionParams paramsMesh = deltaopt.GetParams();
        paramsMesh.S = p;
        deltaopt.SetParams(paramsMesh);
        deltas.push_back(deltaopt.Delta());
    }

    std::cout << "\n=== A2(b): call delta over S mesh ===" << std::endl;
    std::cout << "Call delta vs underlying:" << std::endl;
    for (size_t i = 0; i < deltaSs.size(); ++i)
    {
        std::cout << "S = " << deltaSs[i] << ", Call delta = " << deltas[i] << std::endl;
    }

    // A2(b): clear the vector and test a new mesh value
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

    // A2(c): Using MatrixPricer to compute a grid of greeks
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
    std::cout << "\n=== A2(c): matrix pricer for delta and gamma ===" << std::endl;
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

    // A2(d): Finite difference approximations of delta and gamma for varying h
    callGammaDeltaOption.SetParams(gamma_deltaParams);
    std::cout << std::scientific << std::setprecision(6);
    double exactDelta = callGammaDeltaOption.Delta();
    double exactGamma = callGammaDeltaOption.Gamma();

    std::cout << "\n=== A2(d): accuracy of FD vs h at S = 105 ===" << std::endl;
    for (double h = 1.0; h >= 1e-10; h /= 10)
    {
        double dFD = callGammaDeltaOption.DeltaFD(h);
        double gFD = callGammaDeltaOption.GammaFD(h);
        std::cout << "h = " << h << ", DeltaFD = " << dFD << ", GammaFD = " << gFD << ", Delta error = " << std::abs(dFD - exactDelta) << ", Gamma error = " << std::abs(gFD - exactGamma) << std::endl;
    }
    std::cout << std::defaultfloat;
}

// B: Perpetual American options
void RunB()    // perpetual American
{
    // B(a)-(b) Compute prices and Greeks for perpetual American call and put options
    OptionParams perpParams{110, 100, 1.0, 0.1, 0.1, 0.02};
    Dave::Options::PerpetualAmericanOption perpetualCall(perpParams, OptionType::Call);
    std::cout << "\n=== B(a)/(b): perpetual American call and put ===" << std::endl;
    std::cout << "Perpetual American Call option price: " << perpetualCall.Price() << std::endl;
    Dave::Options::PerpetualAmericanOption perpetualPut(perpParams, OptionType::Put);
    std::cout << "Perpetual American Put option price: " << perpetualPut.Price() << std::endl;
    std::cout << "Perpetual call delta (FD, inherited): " << perpetualCall.Delta() << std::endl;
    std::cout << "Perpetual call gamma (FD, inherited): " << perpetualCall.Gamma() << std::endl;
    std::cout << "Perpetual put delta (FD, inherited): " << perpetualPut.Delta() << std::endl;
    std::cout << "Perpetual put gamma (FD, inherited): " << perpetualPut.Gamma() << std::endl;


    // B(c) Mesh for perpetual American options
    // Mesh of underlying prices and corresponding call option prices
    std::vector<double> perpSs = Mesh(90, 140, 5);
    std::vector<double> perpCallprices;
    Dave::Options::PerpetualAmericanOption perpCall (perpParams, OptionType::Call);
    Dave::Options::PerpetualAmericanOption perpPut (perpParams, OptionType::Put);

    for (double p : perpSs)
    {
        OptionParams paramsMesh = perpCall.GetParams();
        paramsMesh.S = p;
        perpCall.SetParams(paramsMesh);
        perpCallprices.push_back(perpCall.Price());
    }

    std::cout << "\n=== B(c): perpetual prices over S mesh ===" << std::endl;
    std::cout << "Call price vs underlying:" << std::endl;
    for (size_t i = 0; i < perpSs.size(); ++i)
    {
        std::cout << "S = " << perpSs[i] << ", Call price = " << perpCallprices[i] << std::endl;
    }

    // Mesh of underlying prices and corresponding put option prices
    std::vector<double> perpPutprices;
    for (double p : perpSs)
    {
        OptionParams paramsMesh = perpPut.GetParams();
        paramsMesh.S = p;
        perpPut.SetParams(paramsMesh);
        perpPutprices.push_back(perpPut.Price());
    }

    std::cout << "Put price vs underlying:" << std::endl;
    for (size_t i = 0; i < perpSs.size(); ++i)
    {
        std::cout << "S = " << perpSs[i] << ", Put price = " << perpPutprices[i] << std::endl;
    }

     // B(d) Using MatrixPricer to compute a grid for perpetual American option prices
    std::vector<std::vector<OptionParams>> perpgrid;
    std::vector<OptionParams> perpSrow;
    for (double S: Mesh(90, 140, 5))
    {
        OptionParams paramsMesh = perpParams; // We cannot use opt.GetParams() because we want to vary S independently
        paramsMesh.S = S;
        perpSrow.push_back(paramsMesh);
    }
    perpgrid.push_back(perpSrow);

    // Using MatrixPricer to compute sigma grid
    std::vector<OptionParams> sigmaRow;
    for (double sigma: Mesh(0.1, 0.3, 0.05))
    {
        OptionParams paramsMesh = perpParams;
        paramsMesh.sig = sigma;
        sigmaRow.push_back(paramsMesh);
    }
    perpgrid.push_back(sigmaRow);

    // Print the computed price grid
    std::vector<std::vector<double>> perpPriceGrid = MatrixPricer(perpgrid, perpCall, PriceOf());
    std::cout << "\n=== B(d): matrix pricer for perpetuals ===" << std::endl;
    for (size_t i = 0; i < perpPriceGrid.size(); ++i)
    {
        if (i == 0)
            std::cout << "Prices varying with S:" << std::endl;
        else if (i == 1)
            std::cout << "Prices varying with sigma:" << std::endl;
        for (size_t j = 0; j < perpPriceGrid[i].size(); ++j)
        {
            if (i == 0)
                std::cout << "S = " << perpgrid[i][j].S << ", ";
            else if (i == 1)
                std::cout << "sigma = " << perpgrid[i][j].sig << ", ";
            std::cout << "Price at grid[" << i << "][" << j << "] = " << perpPriceGrid[i][j] << std::endl;
        }
    }
}

// E: Write European option prices vs underlying asset price to CSV
void RunE()
    { 
        OptionParams params{60, 65, 0.25, 0.08, 0.3, 0.08};
        std::vector<double> Ss = Mesh(40, 90, 1);
        std::vector<double> prices;
        EuropeanOption opt(params, OptionType::Call);

        for (double p : Ss)
        {
            OptionParams paramsMesh = opt.GetParams();
            paramsMesh.S = p;
            opt.SetParams(paramsMesh);
            prices.push_back(opt.Price());
        }

        std::ofstream out("priceVsS.csv");
        out << "S,CallPrice\n";
        for (size_t i = 0; i < Ss.size(); ++i)
            out << Ss[i] << "," << prices[i] << "\n";

        std::cout << "\n=== E: Excel output ===" << std::endl;
        std::cout << "Wrote priceVsS.csv (" << Ss.size() << " rows)" << std::endl;
    }


// Helper function to run the selected part of the code
int main(int argc, char* argv[])
{
    std::string part = (argc > 1) ? argv[1] : "all";

    try
    {
        if (part == "A1" || part == "all") RunA1();
        if (part == "A2" || part == "all") RunA2();
        if (part == "B"  || part == "all") RunB();
        if (part == "E"  || part == "all") RunE();
    }
    catch (const OptionException& e)
    {
        std::cerr << "Option error: " << e.GetMessage() << std::endl;
    }

    return 0;
}
