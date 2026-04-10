cmake_minimum_required(VERSION 3.10)
project(FileSearch)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

file(GLOB SRC
  src/*.cpp
  src/core/*.cpp
)

add_executable(app ${SRC})