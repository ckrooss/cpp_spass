set (CMAKE_CXX_SCAN_FOR_MODULES OFF)
CPMAddPackage("gh:catchorg/Catch2@3.16.1")
CPMAddPackage("gh:google/googletest@1.18.0")
CPMAddPackage("gh:SRombauts/SQLiteCpp#3.4.0")
CPMAddPackage("gh:gsl-lite/gsl-lite@1.1.1")

set (CMAKE_CXX_SCAN_FOR_MODULES ON)
CPMFindPackage(
        NAME mp-units
        VERSION 2.6.0
        GIT_TAG 68e5ee21eaac084cebfd9730a1b0032df7aa4c69
        GITHUB_REPOSITORY mpusz/mp-units
        SOURCE_SUBDIR src
        SYSTEM YES
        EXCLUDE_FROM_ALL YES
        OPTIONS
        "MP_UNITS_BUILD_INSTALL OFF"
        "MP_UNITS_BUILD_CXX_MODULES ON"
        "MP_UNITS_BUILD_IMPORT_STD ON"
        "MP_UNITS_API_CONTRACTS NONE"
)
CPMAddPackage("gh:fmtlib/fmt#12.2.1")
target_compile_definitions(fmt-module PRIVATE
        FMT_IMPORT_STD=1
        FMT_USE_FCNTL=1
)
CPMAddPackage(URI "gh:nlohmann/json#f19ae72ba9be6d51f0c360915228bfd52077f114" OPTIONS "NLOHMANN_JSON_BUILD_MODULES ON")

set (CMAKE_CXX_SCAN_FOR_MODULES OFF)