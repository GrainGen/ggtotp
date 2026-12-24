cmake_minimum_required(VERSION 3.20)

project(ggtotp LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(ggtotp
    src/sha1.c
)

target_include_directories(ggtotp
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)
