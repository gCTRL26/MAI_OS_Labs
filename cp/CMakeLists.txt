cmake_minimum_required(VERSION 3.10)
project(ChatSystem)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS "-Wall -Wextra -pthread")

include_directories(include)

set(COMMON_SRC
    src/shared_memory.cpp
    src/message.cpp
    src/message_queue.cpp
)

add_executable(server 
    ${COMMON_SRC}
    src/server.cpp
    server_main.cpp
)
target_link_libraries(server pthread rt)

add_executable(client
    ${COMMON_SRC}
    src/client.cpp
    client_main.cpp
)
target_link_libraries(client pthread rt)
