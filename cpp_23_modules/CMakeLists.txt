cmake_minimum_required(VERSION 4.5)

project(std_module_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

add_library(bar)
target_sources(bar
    PUBLIC
        FILE_SET CXX_MODULES FILES
            bar.cxx
)

add_executable(foo foo.cxx)
target_link_libraries(foo bar fmt::fmt-module)