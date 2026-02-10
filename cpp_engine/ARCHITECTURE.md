# C++ Engine Architecture

This document outlines the architecture of the C++ rendering engine. The design follows Object-Oriented principles, emphasizing separation of concerns, modularity, and testability.

## Core Components

### 1. `main.cpp`
- **Responsibility**: Application entry point.
- **Function**:
  - Parses command-line arguments to get the path to `scene.json`.
  - Instantiates `ConfigLoader` to load and validate the project configuration.
  - Instantiates the main `Renderer` class with the loaded configuration.
  - Executes the rendering process.
  - Handles top-level exceptions and reports errors.

### 2. Data Model (`config.h`)
- **Responsibility**: Defines the in-memory representation of the `scene.json` data.
- **Function**:
  - Contains all `struct` definitions (`KenBurns`, `Transition`, `Scene`, `VideoSettings`, `ProjectConfig`).
  - Uses the `nlohmann/json` library's macros (`NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE`) to automate the serialization/deserialization process from JSON to the C++ structs. This provides a safe and easy way to map the data contract to a typed, in-memory model.

### 3. `ConfigLoader` (`config_loader.h`, `config_loader.cpp`)
- **Responsibility**: Loading and parsing the `scene.json` file.
- **Function**:
  - Takes a file path in its constructor.
  - Opens and reads the JSON file.
  - Uses `nlohmann/json` to parse the file content into the `ProjectConfig` data model.
  - Performs basic validation (e.g., checking if the file exists and is valid JSON).
  - Returns the fully populated `ProjectConfig` object.

### 4. `ImageUtils` (`image_utils.h`, `image_utils.cpp`)
- **Responsibility**: Handles all image loading and manipulation tasks.
- **Function**:
  - Provides a static utility function `load_and_prepare_image`.
  - This function takes an image path and target dimensions.
  - It loads the image using `cv::imread`.
  - It then calculates the correct scaling to fit the image within the target dimensions while preserving its aspect ratio (letterboxing/pillarboxing).
  - A black canvas of the target dimensions is created, and the resized image is centered on it. This ensures all frames are of a consistent size before other effects are applied.

### 5. `KenBurnsEffect` (`ken_burns.h`, `ken_burns.cpp`)
- **Responsibility**: Calculates the transformation for the Ken Burns effect for any given frame.
- **Function**:
  - A stateful class that is initialized with the effect parameters for a single scene.
  - The core method, `get_transformed_frame`, takes a source image and a `progress` value (`0.0` to `1.0`).
  - It linearly interpolates the zoom and pan values based on the progress.
  - It constructs an affine transformation matrix (`cv::Mat`) representing the scale (zoom) and translation (pan).
  - It applies this transformation to the source image using `cv::warpAffine` to produce the final, transformed frame.

### 6. `Renderer` (`renderer.h`, `renderer.cpp`)
- **Responsibility**: Orchestrates the entire frame-by-frame rendering pipeline.
- **Function**:
  - This is the central component of the engine.
  - It is initialized with the `ProjectConfig`.
  - The main public method is `render_video()`.
  - Inside `render_video()`, it initializes an `cv::VideoWriter` with the specified settings.
  - It then iterates through each scene defined in the config. For each scene, it:
    1.  Calculates the total number of frames for the scene's duration and its outgoing transition.
    2.  Loads the image for the current scene and the next scene (if a transition exists).
    3.  Loops for the total number of frames:
        - Calculates the progress within the scene and/or transition.
        - Gets the transformed frame for the current scene using `KenBurnsEffect`.
        - If in a transition, it also gets the transformed frame for the next scene.
        - It blends the two frames together using `cv::addWeighted` for crossfading.
        - The final `cv::Mat` frame is written to the video file.
  - This design ensures that all logic for timing, transitions, and effects is handled in a structured loop, producing the final video frame by frame.

## Workflow

1.  `python_controller` generates `scene.json`.
2.  `python_controller` invokes `render_engine.exe scene.json`.
3.  `main()` in the C++ app starts.
4.  `ConfigLoader` reads `scene.json` into a `ProjectConfig` struct.
5.  `Renderer` is created with the `ProjectConfig`.
6.  `Renderer::render_video()` is called.
7.  The renderer loops through scenes, using `ImageUtils` to load images, `KenBurnsEffect` to apply transformations, and `cv::VideoWriter` to write frames to the `temp_video_path`.
8.  The C++ process exits.
9.  `python_controller` now has the video-only MP4 and can proceed with audio merging.