#pragma once

#include <string>
#include <vector>
#include "types.h"

namespace ImageUtils {
    // Function to ensure an image is in the correct format/resolution for FFmpeg
    // (Placeholder for future, might convert/resize images if needed)
    bool preprocessImage(const std::string& input_path, const std::string& output_path, const std::string& resolution);
}
