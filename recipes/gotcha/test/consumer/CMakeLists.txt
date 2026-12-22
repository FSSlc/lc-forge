cmake_minimum_required(VERSION 3.20)
project(gotcha_consumer C)

find_package(gotcha CONFIG REQUIRED)

add_library(wrapme SHARED sample.c)
target_link_libraries(wrapme PRIVATE gotcha)

add_executable(gotcha_consumer main.c)
target_link_libraries(gotcha_consumer PRIVATE wrapme gotcha)
