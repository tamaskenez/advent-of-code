add_compile_options(${PROJECT_WARNING_FLAGS})
add_executable(2026_today today.cpp ../common/util.cpp)
target_precompile_headers(2026_today PRIVATE ../common/pch.h)
target_compile_definitions(2026_today PRIVATE INPUT_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/input\")
