cmake_minimum_required(VERSION 3.10.0)
project(practice-cpp VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(practice-cpp main.cpp)

add_subdirectory(SmartPtr)

add_subdirectory(PracticeRanges)