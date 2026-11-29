cmake_minimum_required(VERSION 3.16)
project(MovieTheater LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(theater ${SOURCES})
target_include_directories(theater PRIVATE ${CMAKE_SOURCE_DIR}/include)
