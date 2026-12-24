add_executable(mpu
        main.cpp
)

target_link_libraries(mpu
  PRIVATE
    mp-units::mp-units
)

set_property(TARGET mpu PROPERTY CXX_SCAN_FOR_MODULES ON)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(mpu PRIVATE -ftime-trace)
endif()