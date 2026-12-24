add_executable(modules
    src/main.cpp
    src/MyClass.cpp
)

target_include_directories(modules PRIVATE include)