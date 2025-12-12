cmake_minimum_required(VERSION 3.10)
project(DynamicLibs)

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

add_library(calc1 SHARED src/calc1.c)
add_library(calc2 SHARED src/calc2.c)
target_link_libraries(calc1 m)
target_link_libraries(calc2 m)

add_executable(prog1 prog1.c)
target_link_libraries(prog1 calc1 m)
set_target_properties(prog1 PROPERTIES
    BUILD_RPATH "."
    INSTALL_RPATH "$ORIGIN"
)

add_executable(prog2 prog2.c src/dynamic_lib.c)
target_link_libraries(prog2 dl m)