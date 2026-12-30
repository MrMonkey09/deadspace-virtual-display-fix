cmake_minimum_required(VERSION 3.16)
project(deadspace_virtual_display_fix LANGUAGES CXX)

if(NOT WIN32 OR CMAKE_SIZEOF_VOID_P NEQ 4)
    message(FATAL_ERROR "This proxy DLL must be built for 32-bit Windows (Win32 / x86).")
endif()

add_library(dinput8 SHARED
    src/dinput8_proxy.cpp
    src/dinput8.def
)

set_target_properties(dinput8 PROPERTIES
    OUTPUT_NAME "dinput8"
    PREFIX ""
    MSVC_RUNTIME_LIBRARY "MultiThreaded"
)

target_link_libraries(dinput8 PRIVATE user32 kernel32)
target_compile_options(dinput8 PRIVATE /O2 /W3)
