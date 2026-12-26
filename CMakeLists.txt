cmake_minimum_required(VERSION 3.15)

project(BiliCacheBrowser C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED OFF)
set(CMAKE_C_EXTENSIONS OFF)

message(STATUS "Build Type : ${CMAKE_BUILD_TYPE}")
message(STATUS "System Name : ${CMAKE_SYSTEM_NAME}")
message(STATUS "System Version : ${CMAKE_SYSTEM_VERSION}")

add_subdirectory(third_party third_party)

add_subdirectory(src bin)