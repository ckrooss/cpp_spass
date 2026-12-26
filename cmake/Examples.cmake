# Collect project executables
function(collect_examples dir)
    get_property(targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        get_target_property(type "${target}" TYPE)
        if(type STREQUAL "EXECUTABLE")
            list(APPEND examples "${target}")
        endif()
    endforeach()

    get_property(subdirs DIRECTORY "${dir}" PROPERTY SUBDIRECTORIES)
    foreach(subdir IN LISTS subdirs)
        if(NOT subdir IN_LIST dependency_dirs)
            collect_examples("${subdir}")
        endif()
    endforeach()
    return(PROPAGATE examples)
endfunction()

set(examples "")
collect_examples("${CMAKE_CURRENT_SOURCE_DIR}")

# Use the same targets for CTest and the CI archive.
set(binaries "")
foreach(target IN LISTS examples)
    set(command "${target}")
    if(target STREQUAL "run")
        list(APPEND command "$<TARGET_FILE:modA>" "$<TARGET_FILE:modB>")
    elseif(target STREQUAL "floats" OR target STREQUAL "address_sanitizer")
        # WILL_FAIL would accept any nonzero exit code.
        set(command "${CMAKE_COMMAND}" "-DPROGRAM=$<TARGET_FILE:${target}>"
            -P "${CMAKE_CURRENT_LIST_DIR}/ExpectExitOne.cmake")
    endif()

    add_test(NAME "${target}" COMMAND ${command}
        WORKING_DIRECTORY "$<TARGET_FILE_DIR:${target}>")
    string(APPEND binaries "$<PATH:RELATIVE_PATH,$<TARGET_FILE:${target}>,${CMAKE_BINARY_DIR}>\n")
endforeach()

set_tests_properties(${examples} PROPERTIES TIMEOUT 30)
set_tests_properties(predict PROPERTIES TIMEOUT 600)
set_tests_properties(run PROPERTIES FAIL_REGULAR_EXPRESSION "Error loading")
file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/binaries.txt" CONTENT "${binaries}")
