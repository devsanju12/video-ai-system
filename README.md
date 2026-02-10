# Video AI System

This project is a fully automated cartoon-style AI video generation system, taking a script as input and producing a final video with Ken Burns animation, background music, and voiceovers.

## Architecture

The system is composed of two main parts: a Python orchestration layer and a high-performance C++ render engine.

```
video_ai_system/
│
├── cpp_engine/
│   ├── include/                # C++ header files
│   ├── src/                    # C++ source files
│   ├── CMakeLists.txt          # CMake build configuration for C++ engine
│   └── third_party/            # Third-party C++ libraries (e.g., nlohmann/json)
│
├── python_controller/
│   ├── main.py                 # Main entry point for Python orchestration
│   ├── scene_splitter.py       # Splits script into scenes
│   ├── script_processor.py     # Processes script text
│   ├── tts_generator.py        # Generates Text-to-Speech audio
│   ├── image_generator.py      # Generates/manages images (AI placeholder)
│   ├── config_builder.py       # Builds the scene.json configuration
│   ├── requirements.txt        # Python dependencies
│   └── utils/                  # Python utility functions
│
├── assets/
│   ├── images/                 # Generated or placeholder images
│   ├── audio/                  # Generated voiceovers and background music
│   └── output/                 # Final video and temporary assets
│
├── workspace/
│   ├── script.txt              # Input script for video generation
│   └── scene.json              # Generated JSON scene configuration
│
└── README.md                   # Project documentation
```

## Requirements

To run this system, you will need:

*   **Python 3.x**
*   **pip** (Python package installer)
*   **CMake 3.10 or higher**
*   **A C++17 compatible compiler** (e.g., MSVC on Windows, GCC on Linux, Clang on macOS)
*   **FFmpeg** (must be installed and available in your system's PATH)
*   **nlohmann/json C++ library**: This is a header-only library. For simplicity in this project, it's expected to be placed in `cpp_engine/third_party/nlohmann/json.hpp`. You can download it from [nlohmann/json GitHub](https://github.com/nlohmann/json).

## Setup and Build Instructions

### 1. Clone the repository

```bash
git clone <repository_url>
cd video_ai_system
```

### 2. Python Environment Setup

Create and activate a Python virtual environment:

```bash
python -m venv venv
# On Windows
.\venv\Scripts\activate
# On macOS/Linux
source venv/bin/activate
```

Install Python dependencies:

```bash
pip install -r python_controller/requirements.txt
```

### 3. C++ Dependencies

**nlohmann/json**: Download the `json.hpp` header file from the [nlohmann/json GitHub repository](https://github.com/nlohmann/json/releases) and place it in `cpp_engine/third_party/nlohmann/`.

*   Create the directory if it doesn't exist: `mkdir -p cpp_engine/third_party/nlohmann`
*   Place `json.hpp` inside it.

### 4. Build the C++ Render Engine

Navigate to the `cpp_engine` directory and use CMake to build the project.

```bash
cd cpp_engine
mkdir build
cd build
cmake ..
cmake --build .
```

After a successful build, an executable named `video_renderer_engine` (or `video_renderer_engine.exe` on Windows) will be created in the `cpp_engine/build` directory.

### 5. Install FFmpeg

Ensure FFmpeg is installed on your system and accessible via your system's PATH.

*   **Windows:** Download from [ffmpeg.org](https://ffmpeg.org/download.html) and add the `bin` directory to your system PATH.
*   **macOS:** `brew install ffmpeg`
*   **Linux:** `sudo apt update && sudo apt install ffmpeg` (Debian/Ubuntu) or equivalent for your distribution.

## How to Run

1.  Place your desired script content into `workspace/script.txt`.
2.  (Optional) Place a background music file at `assets/audio/music.mp3`. If not provided, the system will still run but without background music.
3.  Ensure your Python virtual environment is activated and the C++ engine is built.
4.  Run the main Python script from the project root:

    ```bash
    python python_controller/main.py
    ```

The system will:
*   Split the script into scenes.
*   Generate dummy images for each scene.
*   Generate voiceovers for each scene.
*   Create `workspace/scene.json` based on the processed data.
*   Call the C++ render engine to produce `final_render.mp4` in the project root.

## Project Structure Details

### Python Controller Responsibilities:
*   **Scene Splitting:** Divides `script.txt` into logical scenes.
*   **TTS Generation:** Converts scene text into audio files.
*   **Image Generation:** (Placeholder) Simulates AI image generation, creating dummy images.
*   **Config Building:** Constructs the `scene.json` file.
*   **Orchestration:** Coordinates all steps and invokes the C++ renderer.

### C++ Render Engine Responsibilities:
*   **Config Parsing:** Reads and interprets `scene.json`.
*   **Ken Burns Effect:** Applies zoom and pan animations to images using FFmpeg filters.
*   **Video Generation:** Converts images + audio into video segments.
*   **Concatenation:** Joins all scene video segments.
*   **Audio Mixing:** Adds background music with appropriate volume levels.
*   **FFmpeg Automation:** Dynamically builds and executes FFmpeg commands.

## Future Enhancements
*   Integration with actual AI image generation APIs (e.g., DALL-E, Stable Diffusion).
*   More sophisticated TTS services.
*   Advanced Ken Burns animation controls.
*   Additional video effects and transitions.
*   Error handling improvements.
*   Cross-platform build automation for FFmpeg.
*   GUI for easier interaction.

This project aims to provide a robust foundation for an AI-powered video creation pipeline.
