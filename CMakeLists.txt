cmake_minimum_required(VERSION 3.25)
project(aoc2023)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED 1)
file(GLOB sources CONFIGURE_DEPENDS *.cpp *.h)
add_executable(aoc ${sources})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${sources})

target_precompile_headers(aoc PRIVATE pch.h)
