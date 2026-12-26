set(${CMAKE_PROJECT_NAME}_src_list
    main.cpp
    my_ui.cpp
    helper.cpp
    data.cpp
    process_play.cpp
    process_merge.cpp
)
if (CMAKE_SYSTEM_NAME STREQUAL "Windows")
    list(APPEND ${CMAKE_PROJECT_NAME}_src_list
        ${CMAKE_SOURCE_DIR}/platform/helper_win.cpp
        ${CMAKE_SOURCE_DIR}/platform/imgui_init_win32.cpp
    )
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    list(APPEND ${CMAKE_PROJECT_NAME}_src_list
        ${CMAKE_SOURCE_DIR}/platform/helper_linux.cpp
        ${CMAKE_SOURCE_DIR}/platform/imgui_init_linux.cpp
    )
endif()

set(compile_args
    -pedantic
    -Wall
    -Wextra
)
set(link_args
    -static
)
if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
set(link_args "")
endif()

if (CMAKE_BUILD_TYPE STREQUAL "Release")
    list(APPEND compile_args -O2 -Os -ffunction-sections -fdata-sections)
    list(APPEND link_args -s -Wl,--gc-sections)
endif()

add_executable(${CMAKE_PROJECT_NAME} ${${CMAKE_PROJECT_NAME}_src_list})
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/include/)
target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE ${compile_args})
target_link_options(${CMAKE_PROJECT_NAME} PRIVATE ${link_args})
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE ELIB-imgui MLIB-old_project ELIB-nlohmann_json M_E_LIB-subprocess)

add_executable(utility_test
utility_test.cpp
process_play.cpp
process_merge.cpp
helper.cpp
data.cpp
)
target_include_directories(utility_test PRIVATE ${CMAKE_SOURCE_DIR}/include/)
target_compile_options(utility_test PRIVATE ${compile_args})
target_link_options(utility_test PRIVATE ${link_args})
target_link_libraries(utility_test PRIVATE ELIB-imgui MLIB-old_project ELIB-nlohmann_json M_E_LIB-subprocess)