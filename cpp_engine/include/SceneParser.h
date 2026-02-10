#pragma once
#include <string>
#include <vector>
#include "types.h"

class SceneParser {
public:
    SceneParser(const std::string& json_file_path);
    bool parse(video_ai::ProjectConfig& config);

private:
    std::string file_path;
};