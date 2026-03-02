/**
 * @file Graphics.h
 * @brief Visualization and video output for the traffic simulation using OpenCV.
 */

#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <string>
#include <vector>
#include <memory>
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>
#include "TrafficObject.h"

/**
 * @class Graphics
 * @brief Renders the simulation: background image, traffic objects, and optional video output.
 *
 * Loads a map image, draws vehicles and intersections, and can write frames to a video file.
 */
class Graphics
{
public:
    /** @brief Default constructor. */
    Graphics();
    /** @brief Destructor. */
    ~Graphics();

    /** @param filename Path to background/map image. */
    void setBgFilename(std::string filename) { _bgFilename = filename; }
    /** @param trafficObjects All traffic objects to draw. */
    void setTrafficObjects(std::vector<std::shared_ptr<TrafficObject>> &trafficObjects) { _trafficObjects = trafficObjects; };
    /** @param filename Output video file path. */
    void setVideoFilename(std::string filename) { _videoFilename = filename; }
    /** @param seconds Simulation duration in seconds. */
    void setSimulationDuration(int seconds) { _simulationDuration = seconds; }

    /** @brief Main loop: load background, draw objects, write video for the set duration. */
    void simulate();

private:
    /** @brief Loads the background image from _bgFilename. */
    void loadBackgroundImg();
    /** @brief Draws all traffic objects on the current frame. */
    void drawTrafficObjects();
    /** @brief Initializes the video writer for output. */
    void initializeVideoWriter();

    std::vector<std::shared_ptr<TrafficObject>> _trafficObjects; /**< Objects to render. */
    std::string _bgFilename;     /**< Background image path. */
    std::string _windowName;    /**< OpenCV window name (if shown). */
    std::string _videoFilename; /**< Output video path. */
    std::vector<cv::Mat> _images; /**< Frame buffer. */
    cv::VideoWriter _videoWriter; /**< Video writer. */
    bool _headlessMode;         /**< If true, no display window. */
    int _simulationDuration;    /**< Duration in seconds. */
    int _frameCount;            /**< Current frame index. */
    int _fps;                   /**< Frames per second for video. */
};

#endif