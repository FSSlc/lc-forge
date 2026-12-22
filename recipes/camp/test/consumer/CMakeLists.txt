cmake_minimum_required(VERSION 3.20)
project(camp_consumer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(camp REQUIRED)

add_executable(camp_consumer main.cpp)
target_link_libraries(camp_consumer PRIVATE camp)