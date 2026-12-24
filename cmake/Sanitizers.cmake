add_library(cpp_spass_asan INTERFACE)
add_library(cpp_spass::asan ALIAS cpp_spass_asan)

target_compile_options(cpp_spass_asan INTERFACE
    -fsanitize=address
    -fno-omit-frame-pointer
)

target_link_options(cpp_spass_asan INTERFACE
    -fsanitize=address
)