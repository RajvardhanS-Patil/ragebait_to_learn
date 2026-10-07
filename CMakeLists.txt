cmake_minimum_required(VERSION 3.16)
project(AlgoTrap VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find SFML
find_package(SFML 2.5 COMPONENTS graphics window system audio QUIET)

if(NOT SFML_FOUND)
    # Try pkg-config fallback
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SFML REQUIRED sfml-graphics sfml-window sfml-system sfml-audio)
endif()

# Collect all source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create executable
add_executable(algotrap ${SOURCES})

# Include directories
target_include_directories(algotrap PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(SFML_FOUND)
    target_link_libraries(algotrap sfml-graphics sfml-window sfml-system sfml-audio)
else()
    target_include_directories(algotrap PRIVATE ${SFML_INCLUDE_DIRS})
    target_link_libraries(algotrap ${SFML_LIBRARIES})
endif()

# Compiler warnings
target_compile_options(algotrap PRIVATE -Wall -Wextra -O2)
