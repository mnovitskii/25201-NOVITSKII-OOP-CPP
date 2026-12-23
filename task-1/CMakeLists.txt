cmake_minimum_required(VERSION 3.14)
project(bit_array)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bit_array
        BitArray.cpp
        BitArray.h
        main.cpp
)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

add_executable(tests
        test/tests.cpp
        BitArray.cpp
        BitArray.h
)

target_include_directories(tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(tests gtest_main)

enable_testing()
include(GoogleTest)
gtest_discover_tests(tests)
