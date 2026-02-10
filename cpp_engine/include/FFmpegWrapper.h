#pragma once

#include <string>
#include <vector>

class FFmpegWrapper {
public:
    FFmpegWrapper(const std::string& ffmpeg_path = "ffmpeg", const std::string& ffprobe_path = "ffprobe");

    // Executes an FFmpeg command
    bool executeFFmpegCommand(const std::vector<std::string>& args);

    // Executes an FFprobe command and returns its output
    std::string executeFFprobeCommand(const std::vector<std::string>& args);

private:
    std::string ffmpeg_path;
    std::string ffprobe_path;

    // Helper to execute a system command
    std::string executeCommand(const std::string& command);
};
