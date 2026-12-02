cmake_minimum_required(VERSION 3.16)

project(AoC26 LANGUAGES CXX)

add_executable(aoc26 aoc26.cpp)
target_compile_features(aoc26 PRIVATE cxx_std_17)
