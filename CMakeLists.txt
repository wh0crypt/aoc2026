cmake_minimum_required(VERSION 3.20)
project(AdventOfCode2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/day*/*.cpp"
)

foreach(SRC ${SOURCES})
    get_filename_component(BIN_NAME ${SRC} NAME_WE)

    add_executable(${BIN_NAME} ${SRC})

    if(MSVC)
        target_compile_options(${BIN_NAME} PRIVATE /W4)
    else()
        target_compile_options(${BIN_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endforeach()