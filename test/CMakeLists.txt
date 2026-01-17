set(arx_tests_target tests)
add_executable(
        ${arx_tests_target}
        test.cpp
        msvcArxHeader.h
)
target_link_libraries(
        ${arx_tests_target}
        GTest::gtest_main
        arx_lib
)

# stupidly copying all dll's
if(WIN32)
    file(GLOB autocad_dlls
            "${autocad_dir}/*.dll"
    )
#    foreach(autocad_dll ${autocad_dlls})
#        add_custom_command(
#                TARGET "${arx_tests_target}" POST_BUILD
#                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${autocad_dll} "$<TARGET_FILE_DIR:${arx_tests_target}>"
#                COMMAND_EXPAND_LISTS
#        )
#    endforeach()
    add_custom_command(
            TARGET "${arx_tests_target}" POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy -t "$<TARGET_FILE_DIR:${arx_tests_target}>" ${autocad_dlls}
            COMMAND_EXPAND_LISTS
    )
endif()

#[[
TODO rewrite usingTARGET_RUNTIME_DLLS
# copy dll
add_custom_command(
        TARGET "${arx_tests_target}" POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy -t "$<TARGET_FILE_DIR:${arx_tests_target}>" "$<TARGET_RUNTIME_DLLS:${arx_tests_target}>"
        COMMAND_EXPAND_LISTS
)
set(additional_arx_dlls # dll files that are needed by the linker, but which do not have a lib
        "${autocad_dir}/AcDs.dll"
)
# checking the existence of a .dll file
foreach(acad_dll ${additional_arx_dlls})
    set(dll_path "${acad_dll}")
    if(NOT EXISTS ${dll_path})
        message(FATAL_ERROR "ERROR. NOT EXISTS FILE ${dll_path}")
    endif()
endforeach()
add_custom_command(
        TARGET "${arx_tests_target}" POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy -t "$<TARGET_FILE_DIR:${arx_tests_target}>" "${additional_arx_dlls}"
        COMMAND_EXPAND_LISTS
)
]]

gtest_discover_tests(${arx_tests_target})