cmake_minimum_required(VERSION 3.15)
project(signal-lab-146 C)

# ggml dependencies - expect ggml installed or provided as subproject
set(CMAKE_C_STANDARD 11)

option(BUILD_VULKAN "Build Vulkan backend" OFF)
option(BUILD_METAL "Build Metal backend (macOS)" OFF)

# Source files
aux_source_directory(src SRCCS)

# Include paths
include_directories(include)

add_executable(signal-lab-146
    src/llama_main.c
)

# Target info
set_target_properties(signal-lab-146 PROPERTIES
    C_STANDARD 11
    C_EXTENSIONS)
