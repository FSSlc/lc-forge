cmake_minimum_required(VERSION 3.20)
project(qthreads_consumer LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# The exported qthread target links Threads::Threads publicly, but the
# upstream package config does not call find_dependency(Threads).
find_package(Threads REQUIRED)
find_package(qthread REQUIRED)

add_executable(qthreads_consumer main.c)
target_link_libraries(qthreads_consumer PRIVATE qthread)
