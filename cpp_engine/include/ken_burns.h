#pragma once

#include <string>
#include "types.h"

class KenBurnsEffect {
public:
    // Generates an FFmpeg filter string for the Ken Burns effect
    // input_duration_seconds: The duration of the video segment to apply the effect to
    // fps: Frames per second for converting time to frame count
    // resolution: The target resolution of the output video (e.g., "1920x1080")
    // effect_type: e.g., "zoom_in", "zoom_out", "pan_left", "pan_right"
    static std::string generateFilter(double input_duration_seconds, int fps, const std::string& resolution, const std::string& effect_type);

private:
    // Helper to calculate zoompan parameters
    static std::string calculateZoomPan(double duration, const std::string& resolution_str, const std::string& effect_type);
};
