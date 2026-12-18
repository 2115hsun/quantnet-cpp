/*
 * Objective: Implementation of my global mesh function.
 */

#include "Mesh.hpp"
#include "OptionException.hpp"
#include <vector>
#include <cmath>
#include <sstream>

namespace Dave::Options {
std::vector<double> Mesh(double start, double end, double step)
{
    if (step <= 0)
    {
        std::ostringstream oss;
        oss << "Mesh step must be positive, got " << step;
        throw InvalidParameterException(oss.str());
    }

    if (end < start)
    {
        std::ostringstream oss;
        oss << "Mesh end must be greater than or equal to start, got start=" << start << ", end=" << end;
        throw InvalidParameterException(oss.str());
    }
    
    std::vector<double> mesh;
    long n = std::lround((end - start) / step);
    for (long i = 0; i <= n; ++i)
        mesh.push_back(start + i * step);
    return mesh;
}
} // namespace Dave::Options
