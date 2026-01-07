cmake_minimum_required(VERSION 3.16)
project(entry)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(entry SHARED
    signal_napi.cpp
)

target_link_libraries(entry
    libace_napi.z.so
)
