# Python Orchestration Controller Architecture

This document outlines the architecture for the Python-based AI orchestration controller. The controller is the "brain" of the operation, responsible for all AI-driven content generation and for preparing the data required by the C++ rendering engine.

## Core Modules

### 1. `main.py`
- **Responsibility:** The primary entry point and orchestrator.
- **Functionality:**
    - Parses command-line arguments (e.g., input script/topic, output directory).
    - Initializes and calls the various controller modules in the correct sequence.
    - Manages the overall workflow from script to final video.
    - **Workflow:**
        1.  Input script -> `ScenePlanner`
        2.  Scenes -> `AssetGenerator` (generates audio, images)
        3.  Scenes + Assets -> `SubtitleGenerator`
        4.  Scenes + Assets -> `JSONBuilder` -> `scene.json`
        5.  `scene.json` -> `ProcessRunner` (calls C++ engine)
        6.  Rendered Video + Music -> `ProcessRunner` (calls FFmpeg for final audio mix)

### 2. Orchestration Layer (`orchestration/`)
This layer manages the step-by-step process of building the video assets.

- **`scene_planner.py`:**
    - **Responsibility:** Divides the input script into logical scenes.
    - **Logic:** Could be as simple as splitting by paragraph or could involve an LLM to determine thematic breaks.
- **`asset_generator.py`:**
    - **Responsibility:** Generates all required AI assets for each scene.
    - **Logic:** Iterates through each scene text, calling the appropriate `ai_core` modules to generate narration and an accompanying image.
- **`subtitle_generator.py`:**
    - **Responsibility:** Creates a timestamped subtitle file.
    - **Logic:** After audio is generated for each scene, it measures the duration and creates SRT-formatted entries.
- **`json_builder.py`:**
    - **Responsibility:** Constructs the `scene.json` file.
    - **Logic:** Gathers all the generated data (image paths, audio durations, scene structure, Ken Burns parameters) and formats it into the required JSON structure for the C++ engine.
- **`process_runner.py`:**
    - **Responsibility:** A wrapper for executing external command-line tools.
    - **Logic:** Provides a clean interface to run the C++ renderer and any FFmpeg commands, capturing output and handling errors.

### 3. AI Core Layer (`ai_core/`)
This layer contains wrappers for various AI and external services. Each module is designed to be swappable.

- **`tts_generator.py`:**
    - **Interface:** `generate(text: str, output_path: str) -> float` (returns audio duration).
    - **Implementation:** Uses a library like `edge-tts` or an API like ElevenLabs.
- **`prompt_generator.py`:**
    - **Interface:** `generate(text: str) -> str`.
    - **Implementation:** Uses an LLM (e.g., via `openai` library) to create a descriptive image prompt from the scene's narration text.
- **`image_generator.py`:**
    - **Interface:** `generate(prompt: str, output_path: str) -> str`.
    - **Implementation:** Uses a library (e.g., `stability-sdk`) or an API (e.g., DALL-E 3) to generate an image. Can also be implemented to pull from a stock image site like Pexels.

### 4. Utilities (`utils/`)
- **`file_handler.py`:** Contains helper functions for creating directories, cleaning up temporary files, etc.
- **`config.py`:** Manages API keys, file paths, and other configuration constants. Avoids hardcoding values in the main logic.

## Conceptual Flow Diagram

```mermaid
graph TD
    A[Input: Text Script] --> B{main.py};

    subgraph Orchestration
        B --> C[ScenePlanner];
        C --> D[AssetGenerator];
        D --> E[SubtitleGenerator];
        E --> F[JSONBuilder];
    end

    subgraph AI Core
        D -- uses --> G[TTSGenerator];
        D -- uses --> H[PromptGenerator];
        H --> I[ImageGenerator];
    end

    F --> J(scene.json);
    B --> K[ProcessRunner];
    J --> K;

    subgraph External Processes
        K -- calls --> L[C++ Renderer];
        L --> M(video_no_music.mp4);
        M --> K;
        K -- calls --> N[FFmpeg];
    end

    N --> O[Final Video.mp4];
```
