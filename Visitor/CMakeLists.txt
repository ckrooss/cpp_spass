add_executable(visitor_test
  src/main.cpp
  src/Visitor.cpp
  src/Bilanzposten.cpp
)

target_include_directories(visitor_test PUBLIC include)
