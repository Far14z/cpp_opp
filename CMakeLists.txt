cmake_minimum_required(VERSION 4.2)
project(cpp_open)

# Set C++ Standard to C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

# Include the directories containing the header files
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
        main.cpp
        src/Resource.cpp
        src/Executable.cpp)

add_executable(cpp_open_review ${SOURCES})
