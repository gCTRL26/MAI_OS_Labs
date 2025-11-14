cmake_minimum_required(VERSION 3.20)
project(03)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
    src/calculator.cpp
    src/os.cpp
)

set(HEADERS
    include/calculator.hpp
    include/os.hpp
)

add_executable(calc ${SOURCES} ${HEADERS})

target_include_directories(calc PRIVATE include)
configure_file(numbers.txt numbers.txt COPYONLY)