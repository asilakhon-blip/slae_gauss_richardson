cmake_minimum_required(VERSION 3.10)
project(slae_gauss_richardson CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(slae src/slae_main.cpp src/slae.cpp)
target_include_directories(slae PRIVATE include)

file(COPY data DESTINATION ${CMAKE_BINARY_DIR})
