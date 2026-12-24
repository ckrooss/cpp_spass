add_executable(allocator main.cpp)
target_link_libraries(allocator fmt::fmt-module)
enable_modules(allocator)