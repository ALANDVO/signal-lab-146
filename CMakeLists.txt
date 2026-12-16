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
include_directories(ggml-stub/include)

# ggml stub library
aux_source_directory(ggml-stub SRCCS_GGML)

add_library(ggml-stub STATIC ${SRCCS_GGML})
target_include_groups(ggml-stub PUBLIC PRIVATE ggml-stub/include)

# Source files
add_executable(signal-lab-146
    src/llama_main.c
)

target_link_libraries(signal-lab-146 PRIVATE ggml-stub)

# Target info
set_target_properties(signal-lab-146 PROPERTIES
    C_STANDARD 11
    C_EXTENSIONS)
