# floats returns a true comparison, and address_sanitizer triggers a dangling read.
execute_process(COMMAND "${PROGRAM}" RESULT_VARIABLE status ERROR_VARIABLE stderr)
if(NOT status STREQUAL "1")
    message(FATAL_ERROR "${PROGRAM} returned ${status}, expected 1\n${stderr}")
endif()
get_filename_component(name "${PROGRAM}" NAME)
if(name STREQUAL "address_sanitizer" AND NOT stderr MATCHES "ERROR: AddressSanitizer: heap-use-after-free")
    message(FATAL_ERROR "Missing expected AddressSanitizer report\n${stderr}")
endif()
