cmake_minimum_required(VERSION 4.5)

project(std_module_example LANGUAGES CXX)

add_library(bar)
target_sources(bar
    PUBLIC
        FILE_SET CXX_MODULES FILES
            bar.cxx
)
set_property(TARGET bar PROPERTY CXX_SCAN_FOR_MODULES ON)

add_executable(foo foo.cxx)
target_link_libraries(foo bar fmt::fmt-module)

set_property(TARGET foo PROPERTY CXX_SCAN_FOR_MODULES ON)