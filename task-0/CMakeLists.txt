cmake_minimum_required(VERSION 3.14)
project(word_count)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(word_count_lib
        FileReader.cpp
        FileReader.h
        Parser.cpp
        Parser.h
        StatisticStorage.cpp
        StatisticStorage.h
        CSVFileWriter.cpp
        CSVFileWriter.h
)

target_include_directories(word_count_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(word_count main.cpp)
target_link_libraries(word_count word_count_lib)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(word_count_tests
        test/ParserTest.cpp
        test/StatisticStorageTest.cpp
)

target_link_libraries(word_count_tests word_count_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(word_count_tests)
