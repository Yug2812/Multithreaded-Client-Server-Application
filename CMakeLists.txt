cmake_minimum_required(VERSION 3.16)

project(MultithreadedClientServer
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(network_common
    src/common/socket_utils.cpp
)

target_include_directories(network_common PUBLIC include)

add_executable(server
    src/server/server.cpp
    src/server/server_main.cpp
)

target_link_libraries(server PRIVATE network_common Threads::Threads)

add_executable(client
    src/client/client.cpp
    src/client/client_main.cpp
)

target_link_libraries(client PRIVATE network_common Threads::Threads)
