cmake_minimum_required(VERSION 3.10)
project(VideoAISystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON) # For Windows DLLs if needed, though for an exe it's less critical

# Define output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/build/lib)

# Prefer local vendored nlohmann/json header if present; fall back to FetchContent.
set(NLOHMANN_LOCAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
if (EXISTS ${NLOHMANN_LOCAL_DIR}/nlohmann/json.hpp)
    message(STATUS "Using local nlohmann/json from third_party.")
    set(NLOHMANN_INCLUDE_DIR ${NLOHMANN_LOCAL_DIR})
else()
    include(FetchContent)
    FetchContent_Declare(
      nlohmann_json_src
      GIT_REPOSITORY https://github.com/nlohmann/json.git
      GIT_TAG        v3.11.2 # Use a specific version tag
    )
    # Populate the source directory without configuring it as a separate project
    FetchContent_Populate(nlohmann_json_src)
    set(NLOHMANN_INCLUDE_DIR ${nlohmann_json_src_SOURCE_DIR}/include)
endif()

# Define source files
set(SOURCE_FILES
    src/main.cpp
    src/ConfigLoader.cpp
    src/ImageUtils.cpp
    src/KenBurnsEffect.cpp
    src/Renderer.cpp
    src/VideoRenderer.cpp
    src/FFmpegWrapper.cpp
)

# Add the executable
add_executable(video_renderer_engine ${SOURCE_FILES})

# Link libraries (if any, e.g., if using external libs like OpenCV, boost, etc.)
# For now, we don't have external libraries to link against,
# but if nlohmann/json were a compiled library, we would link it here.
# target_link_libraries(video_renderer_engine some_library)

target_include_directories(video_renderer_engine
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${NLOHMANN_INCLUDE_DIR} # Add nlohmann/json's include path
)
