/*
 * Objective: Declaration of the ShapeVisitor class, a boost::static_visitor<void>
 *            that moves a Point, Line or Circle by the offsets set in its
 *            constructor.
 */

#ifndef SHAPEVISITOR_HPP
#define SHAPEVISITOR_HPP

#include <boost/variant.hpp>
#include "Point.hpp"
#include "Line.hpp"
#include "Circle.hpp"

namespace Dave::CAD {
class ShapeVisitor
{
private:
    // TODO

public:
    // TODO
};
} // namespace Dave::CAD

#endif
