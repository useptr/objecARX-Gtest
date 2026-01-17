cmake_minimum_required(VERSION 4.0)
project(ObjectARX_GTest LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)

# check available platform
if(NOT WIN32)
    message(FATAL_ERROR "Project supports only Windows")
endif()
if(NOT MSVC)
    message(FATAL_ERROR "Project supports only MSVC compiler")
endif()

# your local paths
set(objectarx_dir "C:/ObjectARX2026")                     # TODO replace with your actual path
set(autocad_dir "C:/Program Files/Autodesk/AutoCAD 2026") # TODO replace with your actual path

add_library(arx_lib INTERFACE)
set(common_msvc_definitions
        _CRT_STDIO_ISO_WIDE_SPECIFIERS=1
)
if(MSVC)
    set(arx_lib_definitions
            _ALLOW_RTCc_IN_STL
            _WIN32_IE=0x0600
            WIN
            WIN32
            _CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES=1
            _CRT_SECURE_CPP_OVERLOAD_STANDARD_NAMES_COUNT=1
            _AFXDLL
            UNICODE
            _UNICODE
#            _CRT_STDIO_ISO_WIDE_SPECIFIERS=1
    )
    list(APPEND arx_lib_definitions ${common_msvc_definitions})
    target_compile_definitions(arx_lib INTERFACE ${arx_lib_definitions})
#<DisableSpecificWarnings>4456;4457;%(DisableSpecificWarnings)</DisableSpecificWarnings>
endif()

# include directories (where .h are searched)
set(arx_include_dirs
        ${objectarx_dir}/inc
        ${objectarx_dir}/inc-x64
)
target_include_directories(arx_lib INTERFACE ${arx_include_dirs})

# library directories (where .lib are searched)
set(arx_lib_dirs ${objectarx_dir}/lib-x64)
target_link_directories(arx_lib INTERFACE ${arx_lib_dirs})

# link libraries
set(dbx_libs
        acpal       # dll exist
        acdb25      # dll exist
        acge25      # dll exist
        acgiapi
        acISMobj25  # exist acISMobj25.dbx
        rxapi
)
set(arx_libs
        accore      # dll exist
        acad
        acui25      # dll exist
        adui25      # dll exist
)
# check that all the necessary .lib and .dll files exist
set(all_arx_libs ${dbx_libs} ${arx_libs})
foreach(lib ${all_arx_libs})
    # checking the existence of a .lib file
    set(lib_path "${objectarx_dir}/lib-x64/${lib}.lib")
    if(NOT EXISTS ${lib_path})
        message(FATAL_ERROR "ERROR. NOT EXISTS FILE ${lib_path}")
    endif()
    # checking the existence of a .dll file
#    set(dll_path "${autocad_dir}/${lib}.dll")
#    if(NOT EXISTS ${dll_path})
#        message(FATAL_ERROR "ERROR. NOT EXISTS FILE ${dll_path}")
#    endif()

    # creating a separate target for each ObjectARX library
    #    add_library(autocad_${lib} SHARED IMPORTED)
    #    set_target_properties(autocad_${lib} PROPERTIES
    #            IMPORTED_LOCATION "${dll_path}" # TARGET_RUNTIME_DLLS is evaluated by IMPORTED_LOCATION https://cmake.org/cmake/help/v3.24/manual/cmake-generator-expressions.7.html#genex:TARGET_RUNTIME_DLLS
    #            IMPORTED_IMPLIB "${lib_path}"
    #    )
    #    # adding it to the interface goal
    #    target_link_libraries(arx_lib INTERFACE autocad_${lib})
endforeach()
target_link_libraries(arx_lib INTERFACE ${dbx_libs} ${arx_libs})

# Add Google C++ Testing Framework
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

if(MSVC)
    # Settings so that gtest compiles with the same CRT and MFC
    target_compile_definitions(gtest PRIVATE ${common_msvc_definitions})
    target_compile_definitions(gtest_main PRIVATE ${common_msvc_definitions})
endif()

include(GoogleTest)
add_subdirectory(test)