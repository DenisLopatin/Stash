cmake_minimum_required(VERSION 3.28)

project(stash C)
set(CMAKE_C_STANDARD 23)

add_executable(stash src/stash.c)

enable_testing()
add_subdirectory(test)
