cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED 1)
add_compile_options(${PROJECT_WARNING_FLAGS})

source_group(TREE ${AOC_COMMON_DIR} FILES ${AOC_COMMON_SOURCES})

file(GLOB sources CONFIGURE_DEPENDS *.cpp *.h)
add_executable(aoc2022 ${sources} ${AOC_COMMON_SOURCES})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${sources})
target_precompile_headers(aoc2022 PRIVATE ${AOC_COMMON_DIR}/pch.h)
target_include_directories(aoc2022 PRIVATE ${AOC_COMMON_DIR})
target_compile_definitions(aoc2022 PRIVATE INPUT_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/input\")
