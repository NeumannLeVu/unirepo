cmake_minimum_required(VERSION 3.25)
project(hw02)

set(CMAKE_CXX_STANDARD 14)

add_executable(hw02
        sample.cpp)

target_link_libraries(${PROJECT_NAME} crypto)
