cmake_minimum_required(VERSION 3.25)

project(LightEngine
    VERSION 0.1.0
    DESCRIPTION "LightEngine - Personal C++20 Game Engine"
    LANGUAGES C CXX
)

# ------------------------------------------------------------------------------
# Global C++20 & Build Configuration
# ------------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Put all build outputs in predictable directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

# ------------------------------------------------------------------------------
# Project-wide compiler warnings & flags (applied ONLY to our own targets)
# ------------------------------------------------------------------------------
add_library(LightEngineBuildOptions INTERFACE)

if(MSVC)
    target_compile_options(LightEngineBuildOptions INTERFACE
        /W4                     # High warning level for our own code
        /external:anglebrackets # Treat <...> third-party headers as external
        /external:W0            # Suppress warnings inside third-party headers
        /permissive-            # Strict C++ standard conformance
        /utf-8                  # Source & execution charset UTF-8
        /Zc:__cplusplus         # Accurate __cplusplus macro value
    )
    target_compile_definitions(LightEngineBuildOptions INTERFACE
        NOMINMAX            # Prevent Windows.h min/max macro pollution
        WIN32_LEAN_AND_MEAN # Exclude rarely-used Windows headers
        _CRT_SECURE_NO_WARNINGS
    )
else()
    target_compile_options(LightEngineBuildOptions INTERFACE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# ------------------------------------------------------------------------------
# Third-Party Dependencies
# ------------------------------------------------------------------------------
include(cmake/Dependencies.cmake)

# ------------------------------------------------------------------------------
# Engine & Applications
# ------------------------------------------------------------------------------
add_subdirectory(engine)
add_subdirectory(sandbox)
