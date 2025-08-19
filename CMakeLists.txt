
cmake_minimum_required(VERSION 3.16)
project(MathForge LANGUAGES CXX VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(mathforge
    src/expr.cpp
    src/parser.cpp
    src/polynomial.cpp
    src/matrix.cpp
)

target_include_directories(mathforge PUBLIC include)

add_executable(demo examples/demo.cpp)
target_link_libraries(demo PRIVATE mathforge)

enable_testing()
add_executable(run_tests tests/tests.cpp)
target_link_libraries(run_tests PRIVATE mathforge)
add_test(NAME basic COMMAND run_tests)
