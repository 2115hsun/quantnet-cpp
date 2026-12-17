/*
 * Objective: Single test program for Groups A and B, with one section per
 *            homework item: prices, parity, mesh and matrix pricing, the
 *            greeks (exact and divided differences), and perpetual American
 *            options.
 */

#include <iostream>
#include <vector>
#include "OptionParams.hpp"
#include "OptionException.hpp"
#include "EuropeanOption.hpp"
#include "PerpetualAmericanOption.hpp"
#include "Mesh.hpp"
#include "MatrixPricer.hpp"

int main()
{
    using namespace Dave::Options;

    // ---------- A(a) Exact prices, Batches 1 to 4 (b = r)
    // Batch 1: T = 0.25, K = 65,  sig = 0.30, r = 0.08, S = 60   (C = 2.13337,  P = 5.84628)
    // Batch 2: T = 1.0,  K = 100, sig = 0.2,  r = 0.0,  S = 100  (C = 7.96557,  P = 7.96557)
    // Batch 3: T = 1.0,  K = 10,  sig = 0.50, r = 0.12, S = 5    (C = 0.204058, P = 4.07326)
    // Batch 4: T = 30.0, K = 100, sig = 0.30, r = 0.08, S = 100  (C = 92.17570, P = 1.24750)
    // TODO

    // ---------- A(b) Put-call parity: price from parity, and check a call/put pair
    // TODO

    // ---------- A(c) Prices over a range of S (e.g. 10, 11, ..., 50) with Mesh()
    // TODO

    // ---------- A(d) Matrix of parameters in, matrix of prices out (MatrixPricer)
    // TODO

    // ---------- Greeks (a) Exact delta and gamma for futures options
    // K = 100, S = 105, T = 0.5, r = 0.1, b = 0, sig = 0.36  (delta call = 0.5946, delta put = -0.3566)
    // TODO

    // ---------- Greeks (b) Call delta over a range of S with Mesh()
    // TODO

    // ---------- Greeks (c) Matrix of delta and gamma (MatrixPricer with DeltaOf, GammaOf)
    // TODO

    // ---------- Greeks (d) Divided differences for several h, compared with the exact values
    // TODO

    // ---------- B(a)(b) Perpetual American prices
    // K = 100, sig = 0.1, r = 0.1, b = 0.02, S = 110  (C = 18.5035, P = 3.03106)
    // TODO

    // ---------- B(c) Perpetual prices over a range of S with Mesh()
    // TODO

    // ---------- B(d) Matrix of perpetual American prices (MatrixPricer)
    // TODO

    // ---------- Invalid parameters are caught as OptionException
    // TODO

    return 0;
}
