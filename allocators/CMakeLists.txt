add_library(allocator-module)
target_sources(allocator-module
    PUBLIC
        FILE_SET CXX_MODULES FILES
            allocator-module.cxx
)
target_link_libraries(allocator-module fmt::fmt-module)

add_executable(allocator main.cpp)
target_link_libraries(allocator allocator-module)