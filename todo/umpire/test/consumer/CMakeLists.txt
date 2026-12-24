cmake_minimum_required(VERSION 3.23)
project(umpire_consumer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(umpire REQUIRED)

add_executable(umpire_consumer main.cpp)
target_link_libraries(umpire_consumer PRIVATE umpire::umpire)
