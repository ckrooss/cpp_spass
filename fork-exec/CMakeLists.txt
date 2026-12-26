add_executable(fork-exec main.cpp)
add_executable(fork-exec-child child.cpp)

# The parent launches ./child from its working directory.
add_dependencies(fork-exec fork-exec-child)
add_custom_command(TARGET fork-exec-child POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E create_symlink "$<TARGET_FILE_NAME:fork-exec-child>" child
    WORKING_DIRECTORY "$<TARGET_FILE_DIR:fork-exec-child>"
    VERBATIM
)
