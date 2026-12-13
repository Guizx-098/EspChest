cmake_minimum_required(VERSION 3.22)
project(EspChest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PRELOADER_ANDROID_ROOT
    "${CMAKE_CURRENT_SOURCE_DIR}/preloader-android"
    CACHE PATH "Preloader SDK")

if(NOT EXISTS "${PRELOADER_ANDROID_ROOT}/CMakeLists.txt")
    message(FATAL_ERROR "Preloader SDK not found")
endif()

add_subdirectory(
    "${PRELOADER_ANDROID_ROOT}"
    "${CMAKE_BINARY_DIR}/preloader"
)

add_library(EspChest SHARED src/main.cpp)

target_include_directories(EspChest PRIVATE
    "${PRELOADER_ANDROID_ROOT}/include"
)

target_link_libraries(EspChest PRIVATE preloader log)

target_compile_options(EspChest PRIVATE
    -Wall -Wextra -Wpedantic
    -fvisibility=hidden
    -fvisibility-inlines-hidden
)

set_target_properties(EspChest PROPERTIES
    OUTPUT_NAME "EspChest"
)
