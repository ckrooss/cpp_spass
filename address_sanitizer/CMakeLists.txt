add_executable(address_sanitizer
    main.cpp
)

target_link_libraries(address_sanitizer PRIVATE cpp_spass::asan)
