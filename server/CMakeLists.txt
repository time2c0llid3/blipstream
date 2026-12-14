cmake_minimum_required(VERSION 4.3.0)
project(BlipStream)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

aux_source_directory(src SOURCES)
add_executable(serverprog ${SOURCES})
target_include_directories(serverprog PRIVATE include)
target_compile_options(serverprog PRIVATE -Wall -Wextra -Wpedantic)

