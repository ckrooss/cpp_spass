add_executable(testContainer
    src/main.cpp
    src/container.cpp
    src/item.cpp
)

target_link_libraries(testContainer
  PRIVATE
    GTest::gtest
    GTest::gtest_main
)

target_include_directories(testContainer PRIVATE include)
