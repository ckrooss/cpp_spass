add_executable(galois galois.cpp)
enable_modules(galois)
target_link_libraries(galois fmt::fmt-module)