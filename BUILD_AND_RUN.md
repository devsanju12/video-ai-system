# Build and Run Instructions

This guide provides step-by-step instructions to build and run the complete AI video generation pipeline.

## Prerequisites

1.  **C++ Compiler**: A C++17 compatible compiler. On Windows, MinGW-w64 (as part of MSYS2 or standalone) is recommended. On macOS/Linux, GCC or Clang.
2.  **CMake**: Version 3.15 or higher.
3.  **OpenCV**: Version 4.x. You must have the development libraries.
    - **Windows**: Download from the [OpenCV releases page](https://opencv.org/releases/). Unzip to a location like `C:\dev\opencv`. You will need to add the `bin` folder (e.g., `C:\dev\opencv\build\x64\vc15\bin`) to your system's PATH.
    - **macOS (Homebrew)**: `brew install opencv`
    - **Linux (APT)**: `sudo apt-get install libopencv-dev`
4.  **nlohmann/json**: This is a header-only library.
    - Download the `json.hpp` file from the [latest release](https://github.com/nlohmann/json/releases).
    - Create a folder `cpp_engine/third_party/nlohmann`.
    - Place the `json.hpp` file inside it. The final path should be `cpp_engine/third_party/nlohmann/json.hpp`.
5.  **Python**: Python 3.8 or newer.
6.  **FFmpeg**: Download from the [official site](https://ffmpeg.org/download.html) and ensure the executable is in your system's PATH.

## Step 1: Prepare Workspace

Before running the pipeline, you need to set up the `workspace` directory with some placeholder assets.

1.  Create the following directory structure:
    ```
    workspace/
    ├── assets/
    └── output/
    ```
2.  Place two placeholder images in the `assets` folder:
    - `workspace/assets/image1.png`
    - `workspace/assets/image2.png`
3.  The `output` folder will be used for generated files (video, audio).

*Note: In the full application, these assets would be generated automatically by the Python controller.*

## Step 2: Build the C++ Rendering Engine

1.  **Navigate to the C++ engine directory:**
    ```bash
    cd cpp_engine
    ```

2.  **Create a build directory:**
    ```bash
    mkdir build
    cd build
    ```

3.  **Run CMake to configure the project:**

    **On Windows (MinGW):**
    You must tell CMake where to find your OpenCV installation. Replace the path with your actual OpenCV directory.
    ```bash
    cmake .. -G "MinGW Makefiles" -DOpenCV_DIR="C:/dev/opencv/build" 
    ```

    **On macOS/Linux:**
    If OpenCV was installed via a package manager, CMake should find it automatically.
    ```bash
    cmake ..
    ```

4.  **Compile the project:**
    ```bash
    cmake --build .
    ```

    After a successful build, you will find the executable at `cpp_engine/build/render_engine.exe` (or `render_engine` on Linux/macOS).

## Step 3: Run the Python Orchestrator

1.  **Navigate to the Python controller directory:**
    ```bash
    # From the project root
    cd python_controller
    ```

2.  **(Optional) Create a virtual environment:**
    ```bash
    python -m venv venv
    # Windows
    venv\Scripts\activate
    # macOS/Linux
    source venv/bin/activate
    ```

3.  **Install dependencies:**
    (Currently none, but good practice)
    ```bash
    pip install -r requirements.txt
    ```

4.  **Run the main script:**
    ```bash
    python main.py
    ```

## Expected Outcome

1.  The script will print its progress to the console.
2.  **`scene.json`** will be created in the root directory.
3.  The Python script will call the C++ engine. You will see output from the engine in the console.
4.  A video-only file, **`temp_video.mp4`**, will be created in `workspace/output`.
5.  The script will then (if enabled) attempt to merge audio using FFmpeg, creating the final **`final_video.mp4`**.

*Note: The final audio-merging step will be skipped by default because it requires placeholder audio files (`scene_1_audio.mp3`, etc.) to exist in `workspace/output`. The script provides instructions on how to enable this.*