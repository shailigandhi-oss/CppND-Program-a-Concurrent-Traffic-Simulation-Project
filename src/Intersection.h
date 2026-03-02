/**
 * @file Intersection.h
 * @brief Intersection with traffic light and vehicle queue management.
 */

#ifndef INTERSECTION_H
#define INTERSECTION_H

#include <vector>
#include <future>
#include <mutex>
#include <memory>
#include <atomic>
#include "TrafficObject.h"
#include "TrafficLight.h"

// forward declarations to avoid include cycle
class Street;
class Vehicle;

/**
 * @class WaitingVehicles
 * @brief Thread-safe queue of vehicles waiting to enter an intersection.
 *
 * Pairs each vehicle with a promise that is fulfilled when entry is permitted.
 */
class WaitingVehicles
{
public:
    /** @return Number of vehicles in the queue. */
    int getSize();

    /**
     * @param vehicle Vehicle to add to the queue.
     * @param promise Promise to fulfill when this vehicle is allowed to enter.
     */
    void pushBack(std::shared_ptr<Vehicle> vehicle, std::promise<void> &&promise);
    /** @brief Allows the first vehicle in the queue to enter (fulfills its promise). */
    void permitEntryToFirstInQueue();

private:
    std::vector<std::shared_ptr<Vehicle>> _vehicles;  /**< Vehicles waiting to enter. */
    std::vector<std::promise<void>> _promises;        /**< Associated promises. */
    std::mutex _mutex;                                /**< Protects queue operations. */
};

/**
 * @class Intersection
 * @brief Junction where streets meet; has a traffic light and manages vehicle entry.
 *
 * Runs processVehicleQueue() in a thread, releasing one vehicle at a time when
 * the light is green and the intersection is not blocked.
 */
class Intersection : public TrafficObject
{
public:
    /** @brief Default constructor. */
    Intersection();
    /** @brief Destructor. */
    ~Intersection();

    /** @param isBlocked True when a vehicle is occupying the intersection. */
    void setIsBlocked(bool isBlocked);

    /** @param vehicle Vehicle requesting to enter; added to queue with a promise. */
    void addVehicleToQueue(std::shared_ptr<Vehicle> vehicle);
    /** @param street Street connected to this intersection. */
    void addStreet(std::shared_ptr<Street> street);
    /**
     * @param incoming Street from which the vehicle is arriving.
     * @return List of outgoing streets (excluding incoming).
     */
    std::vector<std::shared_ptr<Street>> queryStreets(std::shared_ptr<Street> incoming);
    /** @brief Starts the intersection's queue-processing thread. */
    void simulate();
    /** @param vehicle Vehicle that has left the intersection (unblocks it). */
    void vehicleHasLeft(std::shared_ptr<Vehicle> vehicle);
    /** @return True if the traffic light is green. */
    bool trafficLightIsGreen();

private:
    /** @brief Loop: when green and not blocked, permit one vehicle from queue. */
    void processVehicleQueue();

    std::vector<std::shared_ptr<Street>> _streets;   /**< Streets connected to this intersection. */
    WaitingVehicles _waitingVehicles;                /**< Queue of vehicles waiting to enter. */
    TrafficLight _trafficLight;                      /**< Traffic light controlling the intersection. */
    bool _isBlocked;                                 /**< True when a vehicle is in the intersection. */
    std::atomic<bool> _stopRequested;                /**< Stops the processVehicleQueue loop. */
};

#endif
