set(ELIB-imgui-src
    include/imgui_draw.cpp
    include/imgui_demo.cpp
    include/imgui_tables.cpp
    include/imgui_widgets.cpp
    include/imgui.cpp
    include/imgui_stdlib.cpp
)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    list(APPEND ELIB-imgui-src
        backends/imgui_impl_dx11.cpp
        backends/imgui_impl_win32.cpp
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    list(APPEND ELIB-imgui-src
        backends/imgui_impl_glfw.cpp
        backends/imgui_impl_opengl3.cpp
    )
endif()

add_library(ELIB-imgui STATIC ${ELIB-imgui-src})
target_include_directories(ELIB-imgui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(ELIB-imgui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/backends)

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    target_link_libraries(ELIB-imgui PRIVATE d3d11 d3dcompiler dxgi dwmapi)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(glfw3 REQUIRED)
    find_package(OpenGL REQUIRED)
    target_link_libraries(ELIB-imgui PUBLIC glfw)
    target_link_libraries(ELIB-imgui PRIVATE OpenGL::GL)
endif()