#include "ken_burns.h"
#include <sstream>
#include <iomanip> // For std::fixed and std::setprecision
#include <iostream>
#include <algorithm>

// KenBurnsEffect::generateFilter implementation
std::string KenBurnsEffect::generateFilter(double input_duration_seconds, int fps, const std::string& resolution_str, const std::string& effect_type) {
    std::stringstream filter_ss;
    filter_ss << std::fixed << std::setprecision(4);

    // Parse resolution
    size_t x_pos = resolution_str.find('x');
    int width = std::stoi(resolution_str.substr(0, x_pos));
    int height = std::stoi(resolution_str.substr(x_pos + 1));

    // Define zoom and pan expressions based on effect type
    std::string zoom_expr_raw, x_expr_raw, y_expr_raw;

    // Base zoom and pan values, adjusted for various effects
    double base_zoom_start = 1.0;
    double base_zoom_end = 1.2; // Default zoom-in factor
    double base_pan_amount = 0.1; // 10% of width/height for panning

    const double total_frames = std::max(1.0, input_duration_seconds * static_cast<double>(fps));

    if (effect_type == "ken_burns_zoom_in") {
        std::stringstream temp_zoom_ss;
        temp_zoom_ss << "min(" << base_zoom_start << "+"
                     << "(on/" << total_frames << ")*"
                     << (base_zoom_end - base_zoom_start) << ","
                     << base_zoom_end << ")";
        zoom_expr_raw = temp_zoom_ss.str();
        x_expr_raw = "(iw/2)-(iw/zoom/2)";
        y_expr_raw = "(ih/2)-(ih/zoom/2)";
    } else if (effect_type == "ken_burns_zoom_out") {
        std::stringstream temp_zoom_ss;
        temp_zoom_ss << "max(" << base_zoom_end << "-"
                     << "(on/" << total_frames << ")*"
                     << (base_zoom_end - base_zoom_start) << ","
                     << base_zoom_start << ")";
        zoom_expr_raw = temp_zoom_ss.str();
        x_expr_raw = "(iw/2)-(iw/zoom/2)";
        y_expr_raw = "(ih/2)-(ih/zoom/2)";
    } else if (effect_type == "ken_burns_pan_right") {
        // Slight constant zoom for visual interest during pan
        zoom_expr_raw = std::to_string(base_zoom_start + 0.1);
        // Pan from left edge of zoomed image to right
        x_expr_raw = "iw/2 - (iw/zoom/2) + (" + std::to_string(base_pan_amount) + "*iw*(on/" + std::to_string(total_frames) + "))";
        y_expr_raw = "(ih/2)-(ih/zoom/2)";
    } else if (effect_type == "ken_burns_pan_left") {
        zoom_expr_raw = std::to_string(base_zoom_start + 0.1);
        // Pan from right edge of zoomed image to left
        x_expr_raw = "iw/2 - (iw/zoom/2) - (" + std::to_string(base_pan_amount) + "*iw*(on/" + std::to_string(total_frames) + ")) + " + std::to_string(base_pan_amount * width); // Start further right
        y_expr_raw = "(ih/2)-(ih/zoom/2)";
    } else if (effect_type == "ken_burns_pan_up") {
        zoom_expr_raw = std::to_string(base_zoom_start + 0.1);
        x_expr_raw = "(iw/2)-(iw/zoom/2)";
        y_expr_raw = "ih/2 - (ih/zoom/2) - (" + std::to_string(base_pan_amount) + "*ih*(on/" + std::to_string(total_frames) + ")) + " + std::to_string(base_pan_amount * height); // Start lower
    } else if (effect_type == "ken_burns_pan_down") {
        zoom_expr_raw = std::to_string(base_zoom_start + 0.1);
        x_expr_raw = "(iw/2)-(iw/zoom/2)";
        y_expr_raw = "ih/2 - (ih/zoom/2) + (" + std::to_string(base_pan_amount) + "*ih*(on/" + std::to_string(total_frames) + "))";
    }
    else { // Default to zoom in
        std::stringstream temp_zoom_ss;
        temp_zoom_ss << "min(" << base_zoom_start << "+"
                     << "(on/" << total_frames << ")*"
                     << (base_zoom_end - base_zoom_start) << ","
                     << base_zoom_end << ")";
        zoom_expr_raw = temp_zoom_ss.str();
        x_expr_raw = "(iw/2)-(iw/zoom/2)";
        y_expr_raw = "(ih/2)-(ih/zoom/2)";
    }

    // Construct the FFmpeg zoompan filter string
    // Remove single quotes and apply comma escaping for Windows CMD compatibility
    filter_ss << "zoompan=z='" << zoom_expr_raw << "':"
              << "x='" << x_expr_raw << "':"
              << "y='" << y_expr_raw << "':"
              << "d=1:s=" << resolution_str; // d=1 ensures continuous update per frame

    return filter_ss.str();
}
