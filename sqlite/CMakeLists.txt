add_executable(sqlite_test main.cpp)

target_link_libraries(sqlite_test
    SQLiteCpp
    sqlite3
)

target_compile_options(sqlite_test PUBLIC -fexceptions)