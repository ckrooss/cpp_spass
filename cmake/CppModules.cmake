function(enable_modules name)
    set_property(TARGET ${name} PROPERTY CXX_SCAN_FOR_MODULES ON)
endfunction()