#pragma once

#include <string>
#include <vector>

// Represents a single scene's configuration
struct Scene {
    int id; // Added ID for easier tracking
    std::string text;
    std::string image_path;
    std::string audio_path;
    double duration; // Using double for more precision
    std::string animation_type; // e.g., "ken_burns_zoom_in"
};

// Represents the overall project configuration
struct ProjectConfig {
    std::string project_name;
    int fps;
    std::string resolution; // e.g., "1920x1080"
    std::string background_music;
    std::vector<Scene> scenes;
};