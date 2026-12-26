add_library(baz)
target_sources(baz
    PUBLIC
        FILE_SET CXX_MODULES FILES
            baz.cxx
)

add_library(bar)
target_sources(bar
    PUBLIC
        FILE_SET CXX_MODULES FILES
            bar.cxx
)
target_link_libraries(bar PRIVATE baz)

add_executable(foo foo.cxx)
target_link_libraries(foo bar fmt::fmt-module)
