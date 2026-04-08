cmake_minimum_required(VERSION 3.18)
project(PrimeSolver LANGUAGES CXX)

set(ORTOOLS_ROOT "$ENV{HOME}/or-tools")
list(APPEND CMAKE_PREFIX_PATH "${ORTOOLS_ROOT}")

find_package(ortools REQUIRED)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(solver main.cpp primes.cpp cover.cpp json_writer.cpp)
target_link_libraries(solver PRIVATE ortools::ortools)