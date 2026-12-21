/*
 * Objective: Finite difference (explicit Euler) pricer for the one-factor
 *            Black-Scholes PDE (the course's TestBSPDE1.cpp). Group F: run it
 *            with Batches 1 to 4, compare with the exact prices, and find
 *            the time step k above which the scheme is no longer accurate.
 */

// TestBSPDE1.cpp
//
// Testing 1 factor BS model.
//
// (C) Datasim Education BV 2005-2011
//

#include "FdmDirector.hpp"

#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

namespace BS // Black Scholes
{
	double sig = 0.3;
	double K = 100;
	double T = 30.0;
	double r = 0.08;
	double D = 0.0; // aka q
	double S0 = 100;
	bool isCall = true;          // false = put, true = call
	double Smax = 20*BS::K;        // uses 5*BS::K for Batches 1-3

	double mySigma (double x, double t)
	{

		double sigmaS = sig*sig;

		return 0.5 * sigmaS * x * x;
	}

	double myMu (double x, double t)
	{
		
		return (r - D) * x;
	
	}

	double myB (double x, double t)
	{	
	
		return  -r;
	}

	double myF (double x, double t)
	{
		return 0.0;
	}

	double myBCL (double t)		
	{
		// Put
		return isCall ? 0.0 : K *exp(-r * t);
	}

	double myBCR (double t)
	{
			
		// Put
		return isCall ? BS::Smax - BS::K * exp(-BS::r * t) : 0.0; // P
	}

	double myIC (double x)
	{ // Payoff 
	
		// Put
		return isCall? max(x - K, 0.0) : max(K - x, 0.0);
	}

}


int main()
{
	using namespace ParabolicIBVP;

	// Assignment of functions
	sigma = BS::mySigma;
	mu = BS::myMu;
	b = BS::myB;
	f = BS::myF;
	BCL = BS::myBCL;
	BCR = BS::myBCR;
	IC = BS::myIC;

	
	int J = static_cast<int>(5*BS::K); int N = 10000-1; // k = O(h^2) !!!!!!!!!
	// Read J and N from the user input instead of hardcoded 
	std::cout << "Enter number of spatial steps J: ";
	std::cin >> J;
	std::cout << "Enter number of time steps N: ";
	std::cin >> N;

	double Smax = 20*BS::K;			// uses 5*BS::K for Batches 1-3

	std::cout << "start FDM\n";
	FDMDirector fdir(Smax, BS::T, J, N);

	fdir.doit();
	
	std::cout << "Finished\n";

	double h = Smax / J;
	long j0 = std::lround(BS::S0 / h);

	for (long j = j0-2; j <= j0+2; ++j)
	{
		std::cout << "S =" << fdir.xarr[j] << ", Value = " << fdir.current()[j] << std::endl;
	}

	double maxV = 0.0;
	for (double v : fdir.current())
	{
		if (std::isnan(v)) { maxV = v; break; }   // report nan
		maxV = std::max(maxV, std::abs(v));
	}
	std::cout << "Max |V| on grid = " << maxV << std::endl;

	return 0;
}
