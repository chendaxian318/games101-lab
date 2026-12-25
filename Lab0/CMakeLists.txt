cmake_minimum_required(VERSION 3.15)
project(Transformation LANGUAGES CXX)

# Eigen is header-only. Override with -DEIGEN3_INCLUDE_DIR=... on another machine.
find_path(EIGEN3_INCLUDE_DIR NAMES Eigen/Dense
    HINTS ENV EIGEN3_INCLUDE_DIR
    PATH_SUFFIXES eigen3)
if(NOT EXISTS "${EIGEN3_INCLUDE_DIR}/Eigen/Dense")
    message(FATAL_ERROR "Set EIGEN3_INCLUDE_DIR to the folder containing Eigen/Dense.")
endif()

add_executable(Transformation main.cpp)
target_compile_features(Transformation PRIVATE cxx_std_17)
target_include_directories(Transformation SYSTEM PRIVATE "${EIGEN3_INCLUDE_DIR}")
if(MSVC)
    target_compile_options(Transformation PRIVATE /utf-8)
endif()
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Transformation)
