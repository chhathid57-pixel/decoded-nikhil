cmake_minimum_required(VERSION 3.18)
project(decoded_nxkhil)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(decoded_nxkhil SHARED
    jni_bridge.cpp
    mem_bridge.cpp
    aim.cpp
)

target_include_directories(decoded_nxkhil PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

find_library(log-lib log)
target_link_libraries(decoded_nxkhil ${log-lib})

# Strip noise in release
if (CMAKE_BUILD_TYPE STREQUAL "Release")
  target_compile_options(decoded_nxkhil PRIVATE -O2 -fvisibility=hidden)
endif()
