cmake_minimum_required(VERSION 3.15)
project(aoc)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED YES)

set(WARNINGS_AS_ERRORS 1)

set(ONLY_THIS_YEAR 2026)

# 2022 and later (C++23, warnings from cpp_warnings.cmake).
# Added before the global flags below so those don't apply to them.
include(cpp_warnings.cmake)
set(AOC_COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/common)
set(AOC_COMMON_SOURCES ${AOC_COMMON_DIR}/util.cpp ${AOC_COMMON_DIR}/util.h ${AOC_COMMON_DIR}/pch.h)

# 2015-2021 and codejam2022 (C++17).
if (MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
    if (WARNINGS_AS_ERRORS)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /WX")
    endif()
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wformat -Wall -Wextra -Wconversion")
    if (WARNINGS_AS_ERRORS)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror -pedantic-errors")
    else()
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pedantic")
    endif()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-sign-conversion -Wno-shorten-64-to-32 -Wno-unused-const-variable -Wno-unused-variable")
endif()

include_directories(${CMAKE_SOURCE_DIR})

foreach(year 2022 2023 2026)
    if(NOT ONLY_THIS_YEAR OR (ONLY_THIS_YEAR STREQUAL year))
        add_subdirectory(${year})
    endif()
endforeach()

foreach(year 2015 2016 2017 2018 2019 2020 2021)
  if(NOT ONLY_THIS_YEAR OR (ONLY_THIS_YEAR STREQUAL year))
    add_subdirectory(${year})
  endif()
endforeach()

add_subdirectory(codejam2022)
