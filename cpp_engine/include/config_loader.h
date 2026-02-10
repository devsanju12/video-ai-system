#pragma once

#include "types.h"
#include <string>

#include <nlohmann/json.hpp>

class ConfigLoader {
public:
    // Loads the project configuration from a JSON file
    ProjectConfig loadConfig(const std::string& json_file_path);

private:
    // Parses a single scene from a JSON object
    Scene parseScene(const nlohmann::json& json_scene);

    // Parses the entire project configuration from a JSON object
    ProjectConfig parseProject(const nlohmann::json& json_project);
};
