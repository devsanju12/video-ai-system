#include "FFmpegWrapper.h"
#include <iostream>
#include <stdexcept>
#include <array>
#include <memory>
#include <algorithm> // For std::remove_if
#include <cctype>    // For std::isspace
#include <sstream>   // Required for std::stringstream
#include <cstdlib>   // For system

FFmpegWrapper::FFmpegWrapper(const std::string& ffmpeg_path, const std::string& ffprobe_path)
    : ffmpeg_path(ffmpeg_path), ffprobe_path(ffprobe_path) {}

bool FFmpegWrapper::executeFFmpegCommand(const std::vector<std::string>& args) {
    std::stringstream command_ss;
    command_ss << ffmpeg_path; // Only path is potentially quoted if it contains spaces (handled by the value itself)

    for (const auto& arg : args) {
        command_ss << " " << arg; // Arguments are separated by spaces
    }

    std::string command = command_ss.str();
    std::cout << "Executing FFmpeg: " << command << std::endl;
    std::string output = executeCommand(command);
    
    // Check for common error indicators in output, or rely on exit code
    if (output.find("Error") != std::string::npos || output.find("Failed") != std::string::npos) {
        std::cerr << "FFmpeg output indicates error: " << output << std::endl;
        return false;
    }
    // We can't directly get the exit code from executeCommand with current implementation
    // A robust solution would involve platform-specific process execution to get exit codes.
    return true;
}

std::string FFmpegWrapper::executeFFprobeCommand(const std::vector<std::string>& args) {
    std::stringstream command_ss;
    command_ss << ffprobe_path; // Only path is potentially quoted if it contains spaces (handled by the value itself)

    for (const auto& arg : args) {
        command_ss << " " << arg; // Arguments are separated by spaces
    }

    std::string command = command_ss.str();
    std::cout << "Executing FFprobe: " << command << std::endl;
    std::string output = executeCommand(command);
    
    // Trim whitespace from output
    output.erase(output.begin(), std::find_if(output.begin(), output.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    output.erase(std::find_if(output.rbegin(), output.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), output.end());

    if (output.find("Error") != std::string::npos) {
        std::cerr << "FFprobe output indicates error: " << output << std::endl;
        return "";
    }
    return output;
}

std::string FFmpegWrapper::executeCommand(const std::string& command) {
    // This uses _popen and _pclose for Windows compatibility
    // For Linux/macOS, popen and pclose are used.
    // This is a simplified approach; proper cross-platform process execution
    // for capturing stderr and exit codes is more complex.

    std::array<char, 128> buffer;
    std::string result;
#ifdef _WIN32
    std::unique_ptr<FILE, decltype(&_pclose)> pipe(_popen(command.c_str(), "r"), _pclose);
#else
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(command.c_str(), "r"), pclose);
#endif
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}
