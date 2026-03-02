/**
 * @file Vehicle.h
 * @brief Vehicle entity that drives on streets and passes through intersections.
 */

#ifndef VEHICLE_H
#define VEHICLE_H

#include <memory>
#include "TrafficObject.h"
#include <atomic>

// forward declarations to avoid include cycle
class Street;
class Intersection;

/**
 * @class Vehicle
 * @brief Represents a vehicle that moves along streets toward intersections.
 *
 * Runs its own thread via simulate() and drive(), respecting traffic lights
 * and intersection blocking. Uses shared_from_this for safe shared_ptr usage.
 */
class Vehicle : public TrafficObject, public std::enable_shared_from_this<Vehicle>
{
public:
    /** @brief Default constructor. */
    Vehicle();
    /** @brief Destructor; signals the drive thread to stop. */
    ~Vehicle() { _stopRequested = true; }

    /** @param street The street the vehicle is currently on. */
    void setCurrentStreet(std::shared_ptr<Street> street) { _currStreet = street; };
    /** @param destination Target intersection. */
    void setCurrentDestination(std::shared_ptr<Intersection> destination);

    /** @brief Starts the vehicle's drive thread (simulation loop). */
    void simulate();

    /** @return shared_ptr to this vehicle (for passing to queues/callbacks). */
    std::shared_ptr<Vehicle> get_shared_this() { return shared_from_this(); }

    /** @brief Requests the drive thread to stop. */
    void stop() { _stopRequested = true; }

private:
    /** @brief Main drive loop: moves along street, waits at intersections. */
    void drive();

    std::shared_ptr<Street> _currStreet;            /**< Street the vehicle is currently on. */
    std::shared_ptr<Intersection> _currDestination;  /**< Current destination intersection. */
    double _posStreet;                              /**< Position along current street. */
    double _speed;                                  /**< Speed in m/s. */
    std::atomic<bool> _stopRequested{false};        /**< Flag to stop the drive thread. */
};

#endif