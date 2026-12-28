cmake_minimum_required(VERSION 3.20)

project(UnixShellC LANGUAGES C)

add_executable(shell
    src/main.c
    src/builtins.c
    src/external_executor.c
)

target_include_directories(shell PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)