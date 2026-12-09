cmake_minimum_required(VERSION 3.16)

project(ImageProcessing)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(ImageProcessing main.cpp)

target_link_libraries(ImageProcessing PRIVATE Threads::Threads)