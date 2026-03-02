/**
 * @file TrafficObject.h
 * @brief Base class for all traffic simulation objects (vehicles, streets, intersections).
 */

#ifndef TRAFFICOBJECT_H
#define TRAFFICOBJECT_H

#include <vector>
#include <thread>
#include <mutex>

/**
 * @enum ObjectType
 * @brief Type identifier for traffic simulation objects.
 */
enum ObjectType
{
    noObject,        /**< Uninitialized or unknown object */
    objectVehicle,   /**< Vehicle object */
    objectIntersection, /**< Intersection object */
    objectStreet,    /**< Street/road segment object */
};

/**
 * @class TrafficObject
 * @brief Abstract base class for all entities in the traffic simulation.
 *
 * Provides common interface for position, ID, type, and thread-based simulation.
 * Derived classes: Vehicle, Street, Intersection, TrafficLight.
 */
class TrafficObject
{
public:
    /** @brief Default constructor. */
    TrafficObject();
    /** @brief Destructor; joins all threads launched by this object. */
    ~TrafficObject();

    /** @return Unique integer ID of this traffic object. */
    int getID() { return _id; }
    /** @param x X position in pixels. @param y Y position in pixels. */
    void setPosition(double x, double y);
    /** @param[out] x X position. @param[out] y Y position. */
    void getPosition(double &x, double &y);
    /** @return The ObjectType of this object. */
    ObjectType getType() { return _type; }

    /** @brief Override in derived classes to run simulation logic (e.g. drive, cycle phases). */
    virtual void simulate(){};

protected:
    ObjectType _type;                 /**< Identifies the class type. */
    int _id;                          /**< Unique ID for this traffic object. */
    double _posX, _posY;              /**< Position in pixels. */
    std::vector<std::thread> threads; /**< Threads launched within this object. */
    static std::mutex _mtx;           /**< Mutex shared by all traffic objects for protecting cout. */

private:
    static int _idCnt; /**< Global counter for assigning unique IDs. */
};

#endif