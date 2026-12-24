project(galois)

add_executable(${PROJECT_NAME}
    ${PROJECT_NAME}.cpp
)
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_SCAN_FOR_MODULES ON)
target_link_libraries(${PROJECT_NAME} fmt::fmt-module)