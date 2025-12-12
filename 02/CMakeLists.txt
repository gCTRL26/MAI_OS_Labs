cmake_minimum_required(VERSION 3.20)
project(02)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(matrix src/matrix.cpp)

add_library(thread src/thread.cpp)

add_library(convolution src/convolution.cpp)

target_link_libraries(convolution PRIVATE matrix thread)

add_executable(main main.cpp)

target_link_libraries(main convolution)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(main PRIVATE -Wall -Wextra)
endif()