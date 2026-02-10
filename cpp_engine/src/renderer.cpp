#include "renderer.h"
#include <iostream>

// Base Renderer implementation (can be empty if only concrete VideoRenderer is used)
bool Renderer::render(const ProjectConfig& config, const std::string& output_file) {
    std::cerr << "Base Renderer::render called. This should not happen if VideoRenderer is used." << std::endl;
    return false;
}
