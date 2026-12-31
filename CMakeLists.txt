cmake_minimum_required(VERSION 3.16)
project(RubiksCubeSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

file(GLOB SOURCES CONFIGURE_DEPENDS *.cpp src/*.cpp)
add_executable(solver ${SOURCES})

target_include_directories(solver PRIVATE . src include)
target_link_libraries(rubiks_cube_solver ${OpenCV_LIBS})