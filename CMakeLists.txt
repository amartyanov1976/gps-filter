cmake_minimum_required(VERSION 3.10)
project(gps_filter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная библиотека
add_library(gps_filter
    src/filter_chain.cpp
    src/history_buffer.cpp
    src/filters/satellite_filter.cpp
    src/filters/speed_filter.cpp
    src/filters/jump_filter.cpp
    src/filters/stop_filter.cpp
    src/filters/smoothing_filter.cpp
)

target_include_directories(gps_filter
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Пример приложения
add_executable(gps_filter_example
    examples/main.cpp
)

target_link_libraries(gps_filter_example gps_filter)

# Тесты
option(BUILD_TESTS "Build tests" ON)

if(BUILD_TESTS)
    enable_testing()
    
    # Ищем Google Test
    find_package(GTest REQUIRED)
    
    add_executable(gps_filter_tests
        tests/test_main.cpp
        tests/test_gps_point.cpp
        tests/test_filters.cpp
        tests/test_filter_chain.cpp
    )
    
    target_link_libraries(gps_filter_tests
        gps_filter
        GTest::gtest
        GTest::gtest_main
    )
    
    add_test(NAME gps_filter_tests COMMAND gps_filter_tests)
endif()