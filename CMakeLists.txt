cmake_minimum_required(VERSION 3.20)                    # Minimum required version of CMake
project(file_organiser LANGUAGES CXX)                   # Project name and language
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)                   # Write build/compile_commands.json for IntelliSense

set(CMAKE_CXX_STANDARD 20)                              # Use C++ 20
set(CMAKE_CXX_STANDARD_REQUIRED ON)                     # Fail if the compiler doesn't support C++20

add_library(organiser_core
     src/cli.cpp
)                                                       # Library containing the code implementations

add_executable(organiser                                # Name of the ouptu binary (./build/organiser)
    src/main.cpp
)

target_include_directories(organiser_core PUBLIC        # Include directories
    include
)                                           

target_link_libraries(organiser PRIVATE                 # Let #include "cli.hpp" find include/
    organiser_core
)                                           

# Testing 
include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.7.1
)
FetchContent_MakeAvailable(Catch2)

add_executable(organiser_tests tests/test_cli.cpp)      # Tests executable

target_link_libraries(organiser_tests PRIVATE 
    organiser_core 
    Catch2::Catch2WithMain)

# Enable Testing with CMake
enable_testing()                                        # Turns on CTest for this project
include(Catch)                                          # Load Catch2
catch_discover_tests(organiser_tests)