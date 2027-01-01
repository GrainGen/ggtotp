cmake_minimum_required(VERSION 3.20)

project(ggtotp LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(ggtotp_crypto STATIC
    src/sha/sha1.c
    src/sha/sha224.c
    src/sha/sha256.c
    src/sha/sha384.c
    src/sha/sha512.c
    src/sha/sha512_224.c
    src/sha/sha512_256.c
    src/sha/sha3_common.c
    src/sha/sha3_224.c
    src/sha/sha3_256.c
    src/sha/sha3_384.c
    src/sha/sha3_512.c
    src/sha/shake128.c
    src/sha/shake256.c
)

target_include_directories(ggtotp_crypto
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include/sha/
)

add_executable(ggtotp
    src/main.c
)

target_link_libraries(ggtotp
    PRIVATE
        ggtotp_crypto
)

enable_testing()
add_subdirectory(tests)
