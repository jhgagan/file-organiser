cmake_minimum_required(VERSION 3.20)        # Minimum required version of CMake
project(file_organiser LANGUAGES CXX)        # Project name and language

set(CMAKE_CXX_STANDARD 20)                  # Use C++ 20
set(CMAKE_CXX_STANDARD_REQUIRED ON)         # Fail if the compiler doesn't support C++20

add_executable(organiser                    # Name of the ouptu binary (./build/organiser)
    src/main.cpp
    src/cli.cpp
)

target_include_directories(organiser PRIVATE include)   # Let #include "cli.hpp" find include/