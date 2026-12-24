add_executable(fmtlog
    main.cpp
    fmtlog.cpp
)
target_link_libraries(fmtlog fmt::fmt-module)