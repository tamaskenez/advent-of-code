cmake_minimum_required(VERSION 3.25)
project(aoc)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED 1)

set(WARNINGS_AS_ERRORS 1)
include(cpp_warnings.cmake)
add_compile_options(${PROJECT_WARNING_FLAGS})

set(common_sources common/util.cpp common/util.h common/pch.h)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/common FILES ${common_sources})

file(GLOB sources CONFIGURE_DEPENDS 2022/*.cpp 2022/*.h)
add_executable(aoc2022 ${sources} ${common_sources})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/2022 FILES ${sources})
target_precompile_headers(aoc2022 PRIVATE common/pch.h)
target_include_directories(aoc2022 PRIVATE common)
target_compile_definitions(aoc2022 PRIVATE INPUT_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/2022/input\")

file(GLOB sources CONFIGURE_DEPENDS 2023/*.cpp 2023/*.h)
add_executable(aoc2023 ${sources} ${common_sources})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/2023 FILES ${sources})
target_precompile_headers(aoc2023 PRIVATE common/pch.h)
target_include_directories(aoc2023 PRIVATE common)
target_compile_definitions(aoc2023 PRIVATE INPUT_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/2023/input\")
