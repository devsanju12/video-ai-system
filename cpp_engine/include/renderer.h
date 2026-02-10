#pragma once

#include <string>
#include <vector>
#include "types.h"

class Renderer {
public:
    virtual ~Renderer() = default;

    // Renders the entire project based on the provided configuration
    virtual bool render(const ProjectConfig& config, const std::string& output_file) = 0;
};
