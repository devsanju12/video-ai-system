#pragma once

#include "types.h"
#include "FFmpegWrapper.h"
#include <string>
#include <vector>

class VideoRenderer {
public:
    VideoRenderer(const std::string& ffmpeg_path = "ffmpeg", const std::string& ffprobe_path = "ffprobe");

    // Renders the entire project based on the provided configuration
    bool render(const ProjectConfig& config, const std::string& output_file);

private:
    FFmpegWrapper ffmpeg_wrapper;

    // Helper to render a single scene
    std::string renderScene(const Scene& scene, int scene_index, const std::string& project_resolution, int project_fps);

    // Helper to get audio duration using ffprobe
    double getAudioDuration(const std::string& audio_path);
};
