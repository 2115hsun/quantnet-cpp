/*
 * Objective: Declaration of my global mesh function: a vector of doubles from a
 *            start value to an end value, separated by a mesh size h.
 */

#ifndef MESH_HPP
#define MESH_HPP

#include <vector>
#include <cmath>

namespace Dave::Options {
//Declaration of the global mesh function
std::vector<double> Mesh(double start, double end, double step);
} // namespace Dave::Options

#endif
