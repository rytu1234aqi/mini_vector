cmake_minimum_required(VERSION 3.16)
project(MiniVector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(mini_vector
  src/mini_vector.cpp
)

target_include_directories(mini_vector
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(mini_vector PRIVATE /W4)
else()
    target_compile_options(mini_vector PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

add_executable(test_vector
    tests/test_vector.cpp
)

target_link_libraries(test_vector
    PRIVATE
        mini_vector
)

add_test(NAME mini_vector_tests COMMAND test_vector)
