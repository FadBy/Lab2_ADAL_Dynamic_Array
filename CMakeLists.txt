cmake_minimum_required(VERSION 3.16)
project(DynamicArray LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(dynamic_array_test dynamic_array_test.cc)
target_link_libraries(dynamic_array_test PRIVATE GTest::gtest_main)
target_compile_options(dynamic_array_test PRIVATE -Wall -Wextra -Wpedantic)

add_executable(dynamic_array_demo main.cpp)
target_compile_options(dynamic_array_demo PRIVATE -Wall -Wextra -Wpedantic)

include(GoogleTest)
gtest_discover_tests(dynamic_array_test)
