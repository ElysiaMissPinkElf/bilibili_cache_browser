add_library(MLIB-old_project STATIC item.cpp helper_functions.cpp)
target_include_directories(MLIB-old_project INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(MLIB-old_project PRIVATE ELIB-nlohmann_json)
target_link_libraries(MLIB-old_project PUBLIC M_E_LIB-utfcpp)

set_target_properties(MLIB-old_project PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)