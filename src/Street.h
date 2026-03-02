/**
 * @file Street.h
 * @brief Street/road segment connecting two intersections.
 */

#ifndef STREET_H
#define STREET_H

#include <memory>
#include "TrafficObject.h"

// forward declaration to avoid include cycle
class Intersection;

/**
 * @class Street
 * @brief A one-way street segment between an "in" and "out" intersection.
 *
 * Vehicles travel from the in intersection to the out intersection.
 * Length is used for positioning and travel time.
 */
class Street : public TrafficObject, public std::enable_shared_from_this<Street>
{
public:
    /** @brief Default constructor. */
    Street();

    /** @return Length of the street in meters. */
    double getLength() { return _length; }
    /** @param in Intersection at the entry of the street. */
    void setInIntersection(std::shared_ptr<Intersection> in);
    /** @param out Intersection at the exit of the street. */
    void setOutIntersection(std::shared_ptr<Intersection> out);
    /** @return Exit intersection. */
    std::shared_ptr<Intersection> getOutIntersection() { return _interOut; }
    /** @return Entry intersection. */
    std::shared_ptr<Intersection> getInIntersection() { return _interIn; }

    /** @return shared_ptr to this street. */
    std::shared_ptr<Street> get_shared_this() { return shared_from_this(); }

private:
    double _length;                                    /**< Length of this street in meters. */
    std::shared_ptr<Intersection> _interIn, _interOut;  /**< In and out intersections (one-way: in -> out). */
};

#endif