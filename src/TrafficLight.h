/**
 * @file TrafficLight.h
 * @brief Traffic light with message queue for phase changes and waitForGreen.
 */

#ifndef TRAFFICLIGHT_H
#define TRAFFICLIGHT_H

#include <mutex>
#include <deque>
#include <condition_variable>
#include "TrafficObject.h"

// forward declarations to avoid include cycle
class Vehicle;

/**
 * @class MessageQueue
 * @tparam T Type of messages in the queue.
 * @brief Thread-safe message queue with send/receive; used for traffic light phase updates.
 */
template <class T>
class MessageQueue
{
public:
    /** @param msg Message to send (moved). */
    void send(T &&msg);
    /** @return Next message from the queue (blocks until available). */
    T receive();
    /** @brief Clears the queue. */
    void clear();

private:
    std::deque<T> _queue;            /**< Stored messages. */
    std::condition_variable _condition; /**< Signaled when a message is available. */
    std::mutex _mutex;               /**< Protects _queue. */
};

/**
 * @enum TrafficLightPhase
 * @brief Current phase of a traffic light.
 */
enum class TrafficLightPhase
{
    red,   /**< Red phase – vehicles must wait. */
    green  /**< Green phase – vehicles may proceed. */
};

/**
 * @class TrafficLight
 * @brief Traffic light that cycles red/green and notifies waiters via a message queue.
 *
 * simulate() runs cycleThroughPhases() in a thread. waitForGreen() blocks until
 * the next green phase is sent through the message queue.
 */
class TrafficLight : public TrafficObject
{
public:
    /** @brief Default constructor. */
    TrafficLight();
    /** @brief Destructor. */
    ~TrafficLight();

    /** @brief Blocks until the light turns green (uses message queue). */
    void waitForGreen();
    /** @brief Starts the phase-cycling thread. */
    void simulate();
    /** @return Current phase (red or green). */
    TrafficLightPhase getCurrentPhase();

private:
    /** @brief Infinite loop: cycle red/green and send phases to message queue. */
    void cycleThroughPhases();

    TrafficLightPhase _currentPhase;              /**< Current red/green state. */
    MessageQueue<TrafficLightPhase> _msgQueue;    /**< Queue of phase updates for waitForGreen(). */
};

#endif
