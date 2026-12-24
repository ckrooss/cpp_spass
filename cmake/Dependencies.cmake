CPMAddPackage("gh:fmtlib/fmt#12.2.1")
target_compile_definitions(fmt-module PRIVATE
        FMT_IMPORT_STD=1
        FMT_USE_FCNTL=1
)
set_property(TARGET fmt-module PROPERTY CXX_SCAN_FOR_MODULES ON)

set(NLOHMANN_JSON_BUILD_MODULES ON)
CPMAddPackage("gh:nlohmann/json@3.12.0")
CPMAddPackage("gh:catchorg/Catch2@3.16.1")
CPMAddPackage("gh:google/googletest@1.18.0")
CPMAddPackage("gh:SRombauts/SQLiteCpp#3.4.0")
CPMAddPackage("gh:gsl-lite/gsl-lite@1.1.1")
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
set_property(TARGET mp-units-core PROPERTY CXX_SCAN_FOR_MODULES ON)