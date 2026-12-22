option(ENABLE_CCACHE "Use ccache if available" ON)

if(ENABLE_CCACHE)
    find_program(CCACHE_PROGRAM NAMES ccache)

    if(CCACHE_PROGRAM)
        message(STATUS "Found ccache: ${CCACHE_PROGRAM}")

        foreach(lang IN ITEMS C CXX)
            if(NOT DEFINED CMAKE_${lang}_COMPILER_LAUNCHER)
                set(CMAKE_${lang}_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
            endif()
        endforeach()
    else()
        message(STATUS "ccache not found, building without it")
    endif()
endif()