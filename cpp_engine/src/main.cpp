#include <iostream>
#include <string>
#include <cstdlib> // For std::getenv
#include "config_loader.h"
#include "VideoRenderer.h"
#include "types.h" // Include the new types header

int main(int argc, char* argv[]) {
    std::cout << "Renderer started" << std::endl;
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_scene.json>" << std::endl;
        return 1;
    }

    std::string scene_json_path = argv[1];
    ConfigLoader config_loader;
    ProjectConfig project_config;

    try {
        project_config = config_loader.loadConfig(scene_json_path);
    } catch (const std::exception& e) {
        std::cerr << "Error loading scene config: " << e.what() << std::endl;
        return 1;
    }

    VideoRenderer renderer;
    std::string output_file = "final_render.mp4"; // This could also be configurable

    std::cout << "Starting video rendering..." << std::endl;
    if (renderer.render(project_config, output_file)) {
        std::cout << "Video rendered successfully to " << output_file << std::endl;
    } else {
        std::cerr << "Video rendering failed." << std::endl;
        return 1;
    }

    return 0;
}
