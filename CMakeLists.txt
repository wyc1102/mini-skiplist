cmake_minimum_required(VERSION 3.20)

project(MiniSkiplist LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

find_package(GTest REQUIRED)

add_executable(skiplist_test test/skiplist_test.cc)
target_include_directories(
    skiplist_test
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(skiplist_test PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(skiplist_test)
