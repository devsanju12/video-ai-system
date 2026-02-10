#include "config_loader.h"
#include "types.h" // Include the new types header
#include <fstream>
#include <iostream>

#include <nlohmann/json.hpp>

ProjectConfig ConfigLoader::loadConfig(const std::string& json_file_path) {
    std::ifstream file(json_file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open scene config file: " + json_file_path);
    }

    nlohmann::json json_data;
    file >> json_data;

    return parseProject(json_data);
}

Scene ConfigLoader::parseScene(const nlohmann::json& json_scene) {
    Scene scene;
    scene.id = json_scene.at("id").get<int>();
    scene.text = json_scene.at("text").get<std::string>();
    scene.image_path = json_scene.at("image").get<std::string>();
    scene.audio_path = json_scene.at("audio").get<std::string>();
    scene.duration = json_scene.at("duration").get<double>(); // Use double
    scene.animation_type = json_scene.at("animation").get<std::string>();
    return scene;
}

ProjectConfig ConfigLoader::parseProject(const nlohmann::json& json_project) {
    ProjectConfig config;
    config.project_name = json_project.at("project_name").get<std::string>();
    config.fps = json_project.at("fps").get<int>();
    config.resolution = json_project.at("resolution").get<std::string>();
    config.background_music = json_project.at("background_music").get<std::string>();

    for (const auto& json_scene : json_project.at("scenes")) {
        config.scenes.push_back(parseScene(json_scene));
    }
    return config;
}
