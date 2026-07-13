cmake_minimum_required(VERSION 4.0)
project(ComputerVision)

set(CMAKE_CXX_STANDARD 17)

add_executable(ComputerVision src/main.cpp
        src/Image.cpp
        src/Segmentation.cpp
        third_party/stb.cpp)

target_include_directories(ComputerVision PRIVATE
        include
        third_party
)