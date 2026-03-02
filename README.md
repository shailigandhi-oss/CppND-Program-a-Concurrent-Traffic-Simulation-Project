# Concurrent Traffic Simulation

A C++ traffic simulation that demonstrates modern concurrency and synchronization. Vehicles and intersections run in separate threads; traffic lights use a message queue for phase updates, and vehicles wait at intersections until the light is green. The simulation is visualized with OpenCV and can record output to video.

This project is part of the **Udacity C++ Nanodegree Program**.

---

## Overview

The simulation models a simple road network: **streets** connect **intersections**, each with a **traffic light**. **Vehicles** drive along streets, slow down as they approach an intersection, request entry, and wait (in a queue) until the intersection grants permission and the light is green. After crossing, each vehicle picks a random outgoing street and continues. All of this runs concurrently: every vehicle and every intersection has its own thread, and coordination is done with mutexes, condition variables, and a custom message queue.

The **Graphics** component runs in the main thread, periodically redrawing all traffic objects on a city map and writing frames to an MP4 file. By default the app runs in headless mode (no display window), so it can be used in environments without a GUI.

---

## Features

- **Multithreading**: Each vehicle runs its drive loop in a dedicated thread; each intersection runs a queue-processing thread and a traffic-light phase thread.
- **Message queue**: The traffic light cycles red/green in a thread and pushes each new phase into a thread-safe `MessageQueue`. Vehicles that are allowed to enter call `waitForGreen()`, which blocks on `receive()` until a green phase appears in the queue.
- **Synchronization**: 
  - **Mutexes** protect shared data (e.g. the vehicle queue at an intersection, the message queue, and console output).
  - **Condition variable** in the message queue so receivers block until a message is available.
  - **Promises and futures**: When a vehicle requests entry, it is added to a queue with an associated `std::promise`. The intersection’s queue processor later fulfills that promise (FIFO), granting one vehicle at a time and keeping the intersection logically “blocked” until the vehicle leaves.
- **Two city maps**: 
  - **Paris**: Spoke layout — several streets feed into a central plaza; vehicles are placed on different streets and drive toward the center.
  - **NYC**: Ring plus cross — six intersections in a loop with one extra street cutting across; vehicles are distributed on the loop.
- **Visualization**: OpenCV draws the map and all objects; frames are written to a configurable MP4 path. Simulation duration and frame rate are configurable.

---

## Architecture and Data Flow

1. **Startup**: `main()` builds the chosen city (Paris or NYC): creates intersections and streets, connects them, spawns vehicles and assigns initial street and destination. It then calls `simulate()` on each intersection and each vehicle (starting their threads), and finally starts the Graphics loop.
2. **Vehicle**: In its thread, `Vehicle::drive()` repeatedly updates position along the current street. When progress along the street reaches ~90%, it requests entry by calling `Intersection::addVehicleToQueue(this)`. That call blocks until the intersection grants entry (via the promise) and the vehicle has waited for a green light. After crossing (100%), the vehicle notifies the intersection with `vehicleHasLeft()`, chooses a random outgoing street, and continues.
3. **Intersection**: `processVehicleQueue()` runs in a thread. When the intersection is not blocked and the queue is non-empty, it marks the intersection as blocked and calls `permitEntryToFirstInQueue()`, fulfilling the first vehicle’s promise. That vehicle then runs `waitForGreen()` and, once green, returns from `addVehicleToQueue`. The intersection remains blocked until that vehicle calls `vehicleHasLeft()`.
4. **Traffic light**: `cycleThroughPhases()` runs in a thread and periodically toggles between red and green, pushing each new phase into `MessageQueue`. `waitForGreen()` blocks on `receive()` until it gets a green phase.
5. **Graphics**: Loads the background image, initializes the video writer, then for the configured duration (seconds × fps) sleeps briefly, draws all traffic objects on a copy of the background, and writes the frame. No window is shown in headless mode.

---

## Concurrency Concepts Used

| Concept | Where it’s used |
|--------|------------------|
| `std::thread` | Vehicle drive loop, intersection queue processor, traffic light phase loop |
| `std::mutex` / `std::lock_guard` | Vehicle queue, message queue, shared cout |
| `std::condition_variable` | Message queue: receivers wait until a message is sent |
| `std::promise` / `std::future` | Entry permission: vehicle gets a future that the intersection fulfills when it’s its turn |
| `std::async` | Vehicle calls `addVehicleToQueue` via `std::async` so the wait is asynchronous |
| Message queue (template) | Decouples traffic-light phase producer from vehicles waiting for green |
| `std::atomic<bool>` | Stop flags for vehicle and intersection loops |

---

## Prerequisites

- **C++17** compiler (e.g. g++, clang++)
- **CMake** 3.11.3 or later
- **OpenCV** 4.1 or later (with core, imgproc, highgui, videoio)
- **Doxygen** (optional), for generating API documentation

---

## Building

```bash
mkdir build && cd build
cmake ..
make
```

The executable `traffic_simulation` is produced in `build/`. Run it from the **project root** so relative paths to `data/` (maps and output video) are correct.

---

## Running

From the project root:

```bash
./build/traffic_simulation [options]
```

### Command-line options

| Option | Description | Default |
|--------|-------------|---------|
| `--city <name>` | City map: `paris` or `nyc` | `paris` |
| `--output <file>` | Output video path | `../data/traffic_simulation.mp4` |
| `--duration <sec>` | Simulation duration in seconds | `20` |
| `--vehicles <num>` | Number of vehicles | `6` |
| `--help` | Show usage and exit | — |

### Examples

```bash
# Default: Paris, 20 s, 6 vehicles, video to data/traffic_simulation.mp4
./build/traffic_simulation

# NYC map, 30 s, 4 vehicles
./build/traffic_simulation --city nyc --duration 30 --vehicles 4

# Custom output path
./build/traffic_simulation --output ../data/paris_run.mp4
```

### Data directory

Background images are read from `data/`:

- Paris: `data/paris.jpg`
- NYC: `data/nyc.jpg`

Create `data/` and add these images (or adjust paths in code). The output video path is relative to the current working directory; typically it is set to something under `data/` (e.g. `../data/traffic_simulation.mp4` when running from `build/`).

---

## Project Structure

| Path | Description |
|------|-------------|
| **TrafficObject** (`TrafficObject.h`, `.cpp`) | Base class for all traffic entities: unique ID, position, and a list of threads to join in the destructor. Defines virtual `simulate()`. |
| **Vehicle** (`Vehicle.h`, `.cpp`) | Moves along a street, requests entry at the destination intersection (via queue + promise/future), waits for green via the intersection’s traffic light message queue, then chooses the next street and repeats. Uses `enable_shared_from_this` for safe shared_ptr in async calls. |
| **Street** (`Street.h`, `.cpp`) | One-way segment between an “in” and “out” intersection; stores length and shared_ptrs to both intersections. |
| **Intersection** (`Intersection.h`, `.cpp`) | Holds a list of connected streets, a `WaitingVehicles` queue (vehicles + promises), and a `TrafficLight`. Runs `processVehicleQueue()` in a thread and grants entry one vehicle at a time when not blocked. |
| **WaitingVehicles** (in `Intersection.h`, `.cpp`) | Thread-safe FIFO of (vehicle, promise) pairs; `permitEntryToFirstInQueue()` fulfills the first promise and removes the pair. |
| **TrafficLight** (`TrafficLight.h`, `.cpp`) | Cycles red/green in a thread and pushes phases into a `MessageQueue<TrafficLightPhase>`. `waitForGreen()` blocks on `receive()` until green. |
| **MessageQueue** (in `TrafficLight.h`, `.cpp`) | Template class: `send(T&&)` and `T receive()` with mutex and condition variable so receivers block when the queue is empty. |
| **Graphics** (`Graphics.h`, `.cpp`) | Loads background image, draws all traffic objects each frame, writes to an MP4 file. Headless by default; duration and fps are configurable. |
| **TrafficSimulator-Final.cpp** | `main()`: parses options, builds Paris or NYC (intersections, streets, vehicles), starts all simulation threads, runs the Graphics loop, then signals vehicles to stop. |

---

## Documentation

API documentation is generated with [Doxygen](https://www.doxygen.nl/). Source comments use Doxygen style (`@file`, `@class`, `@param`, `@return`, etc.).

**Generate docs:**

```bash
doxygen Doxyfile
```

Output is written to `docs/html/`. Open `docs/html/index.html` in a browser to browse classes, files, and member lists. The `docs/` directory is in `.gitignore`, so generated files are not committed.

---

## License

For use in conjunction with the Udacity C++ Nanodegree Program.
