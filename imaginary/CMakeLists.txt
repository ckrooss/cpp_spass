add_executable(imaginary main.cpp)
target_link_libraries(imaginary PUBLIC fmt::fmt-module)
include_directories(include)

add_executable(imaginary-catch tests/imaginary_catch.cpp)
target_link_libraries(imaginary-catch pthread Catch2::Catch2WithMain)

add_executable(imaginary-gtest tests/imaginary_gtest.cpp)
target_link_libraries(imaginary-gtest pthread GTest::gtest_main)
