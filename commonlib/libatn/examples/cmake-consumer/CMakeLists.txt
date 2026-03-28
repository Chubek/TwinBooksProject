cmake_minimum_required(VERSION 3.16)
project(libatn_cmake_consumer C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

find_package(libatn CONFIG REQUIRED)

add_executable(cmake_consumer main.c)
target_link_libraries(cmake_consumer PRIVATE libatn::libatn)
