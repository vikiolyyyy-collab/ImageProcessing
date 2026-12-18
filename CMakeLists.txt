cmake_minimum_required(VERSION 3.16)

project(ImageProcessing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_library(image_processing STATIC filters.cpp processing.cpp)
target_link_libraries(image_processing PUBLIC Threads::Threads)

add_executable(ImageProcessing main.cpp)
target_link_libraries(ImageProcessing PRIVATE image_processing)

enable_testing()

add_executable(ImageTests tests.cpp)
target_link_libraries(ImageTests PRIVATE image_processing)

foreach(test invert double_invert blur edges queue close parallel_invert parallel_blur)
    add_test(NAME ${test} COMMAND ImageTests ${test})
    set_tests_properties(${test} PROPERTIES TIMEOUT 10)
endforeach()
