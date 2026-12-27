cmake_minimum_required(VERSION 3.14)
project(mp2_lab3_translator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(run_tests
    test_main.cpp
    test_vector.cpp
    test_stack.cpp
    test_queue.cpp
    test_translator.cpp
)

# translator.h лежит в этой же папке, а не в include/
target_include_directories(run_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Свой main() есть в test_main.cpp, поэтому нужен только gtest,
# без gtest_main — иначе будет ошибка "multiple definition of main"
target_link_libraries(run_tests GTest::gtest)
