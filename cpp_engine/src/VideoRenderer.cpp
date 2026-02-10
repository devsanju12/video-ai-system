#include "VideoRenderer.h"
#include "ken_burns.h"
#include "image_utils.h"
#include "types.h" // Include the new types header
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip> // For std::fixed and std::setprecision
#include <filesystem>
#include <cstdio>

VideoRenderer::VideoRenderer(const std::string& ffmpeg_path, const std::string& ffprobe_path)
    : ffmpeg_wrapper(ffmpeg_path, ffprobe_path) {}

bool VideoRenderer::render(const ProjectConfig& config, const std::string& output_file) {
    std::vector<std::string> video_segments;
    std::vector<std::string> audio_segments;
    std::vector<std::string> image_inputs; // For concat demuxer

    // Create a temporary file to list video segments for FFmpeg concat demuxer
    std::string concat_demuxer_file = "concat_demuxer.txt";
    std::ofstream demuxer_list(concat_demuxer_file);
    if (!demuxer_list.is_open()) {
        std::cerr << "Error: Could not create concat demuxer list file." << std::endl;
        return false;
    }

    // Temporary list of complex filter inputs
    std::vector<std::string> complex_filter_inputs;
    std::vector<std::string> scene_video_files; // To store paths of rendered scene videos

    for (size_t i = 0; i < config.scenes.size(); ++i) {
        const auto& scene = config.scenes[i];
        std::cout << "Rendering scene " << scene.id << ": " << scene.text << std::endl;

        std::string scene_output_video = "temp_scene_" + std::to_string(scene.id) + ".mp4";
        std::string scene_output_audio = "temp_scene_audio_" + std::to_string(scene.id) + ".wav";
        
        // Ensure image exists and preprocess if necessary
        // For now, we assume image_path is directly usable
        // ImageUtils::preprocessImage(scene.image_path, "processed_" + scene.image_path, config.resolution);

                // Generate Ken Burns filter

                std::string kb_filter = KenBurnsEffect::generateFilter(scene.duration, config.fps, config.resolution, scene.animation_type);

                // FFmpeg command to create video from image with Ken Burns and overlay audio
        // The image needs to be converted to a video stream first.
        // We assume image is correctly sized to config.resolution from Python side.
        std::vector<std::string> scene_args;

        // Input image
        scene_args.push_back("-loop");
        scene_args.push_back("1"); // Loop image indefinitely
        scene_args.push_back("-t");
        scene_args.push_back(std::to_string(scene.duration)); // Duration of the scene
        scene_args.push_back("-i");
        scene_args.push_back(scene.image_path);
        
        // Input audio (voiceover)
        scene_args.push_back("-i");
        scene_args.push_back(scene.audio_path);

        // Filter for Ken Burns effect and scaling
        scene_args.push_back("-vf");
        // Enclose the entire filter string in double quotes for Windows command line parsing.
        // The backslashes within the filter (from escaped commas) should be preserved as single backslashes by cmd.exe.
        scene_args.push_back("\"" + kb_filter + ",format=yuv420p" + "\"");

        // Audio filter: ensure it matches duration
        scene_args.push_back("-af");
        scene_args.push_back("apad,aresample=async=1");
        
        // Output settings
        scene_args.push_back("-c:v");
        scene_args.push_back("libx264");
        scene_args.push_back("-preset");
        scene_args.push_back("fast");
        scene_args.push_back("-c:a");
        scene_args.push_back("aac");
        scene_args.push_back("-b:a");
        scene_args.push_back("192k");
        scene_args.push_back("-r");
        scene_args.push_back(std::to_string(config.fps));
        scene_args.push_back("-pix_fmt");
        scene_args.push_back("yuv420p"); // Important for compatibility
        scene_args.push_back("-shortest"); // Finish when shortest input stream ends (audio in this case)

        scene_args.push_back(scene_output_video);

        std::cout << "Executing FFmpeg for scene video: ";
        for (const auto& arg : scene_args) std::cout << arg << " ";
        std::cout << std::endl;

        if (!ffmpeg_wrapper.executeFFmpegCommand(scene_args)) {
            std::cerr << "Error rendering scene " << scene.id << std::endl;
            demuxer_list.close();
            return false;
        }

        scene_video_files.push_back(scene_output_video);
        demuxer_list << "file '" << scene_output_video << "'\n";
    }
    demuxer_list.close();

    // Concatenate all scene videos
    std::string concatenated_video = "temp_concatenated_video.mp4";
    std::vector<std::string> concat_args = {
        "-f", "concat",
        "-safe", "0", // Allow unsafe file names (e.g., relative paths)
        "-i", concat_demuxer_file,
        "-c", "copy",
        concatenated_video
    };
    std::cout << "Executing FFmpeg for concatenation..." << std::endl;
    if (!ffmpeg_wrapper.executeFFmpegCommand(concat_args)) {
        std::cerr << "Error concatenating scenes." << std::endl;
        return false;
    }

    // Add background music if provided and export final video
    if (!config.background_music.empty() && std::filesystem::exists(config.background_music)) {
        // Adjust background music volume (20% = -14dB approx)
        std::vector<std::string> final_render_args = {
            "-i", concatenated_video,
            "-i", config.background_music,
            "-filter_complex",
            "[1:a]volume=0.2[bga];[0:a][bga]amix=inputs=2:duration=first[aout]",
            "-map", "0:v",
            "-map", "[aout]",
            "-c:v", "copy",
            "-c:a", "aac",
            "-b:a", "192k",
            "-shortest", // Finish when shortest input stream ends (video)
            output_file
        };
        std::cout << "Executing FFmpeg for final render (mixing background music)..." << std::endl;
        if (!ffmpeg_wrapper.executeFFmpegCommand(final_render_args)) {
            std::cerr << "Error during final rendering with background music." << std::endl;
            return false;
        }
    } else {
        std::cout << "Background music not provided or missing. Rendering without mix." << std::endl;
        std::vector<std::string> final_render_args = {
            "-i", concatenated_video,
            "-c", "copy",
            output_file
        };
        if (!ffmpeg_wrapper.executeFFmpegCommand(final_render_args)) {
            std::cerr << "Error during final rendering without background music." << std::endl;
            return false;
        }
    }

    // Clean up temporary files
    remove(concat_demuxer_file.c_str());
    for (const auto& file : scene_video_files) {
        remove(file.c_str());
    }

    return true;
}

double VideoRenderer::getAudioDuration(const std::string& audio_path) {
    std::vector<std::string> args = {
        "-v", "error",
        "-show_entries", "format=duration",
        "-of", "default=noprint_wrappers=1:nokey=1",
        audio_path
    };
    std::string output = ffmpeg_wrapper.executeFFprobeCommand(args);
    if (!output.empty()) {
        try {
            return std::stod(output);
        } catch (const std::exception& e) {
            std::cerr << "Error parsing audio duration from ffprobe: " << e.what() << std::endl;
        }
    }
    return 0.0;
}
