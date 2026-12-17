/*
 * Objective: Declaration of my global mesh function: a vector of doubles from a
 *            start value to an end value, separated by a mesh size h.
 */

#ifndef MESH_HPP
#define MESH_HPP

#include <vector>

namespace Dave::Options {
std::vector<double> Mesh(double start, double end, double h); // start, start + h, ..., end
} // namespace Dave::Options

#endif
