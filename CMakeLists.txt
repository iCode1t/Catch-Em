cmake_minimum_required(VERSION 3.10)
project(catch_em C)

set(CMAKE_C_STANDARD 11)

add_executable(catch-em
    src/main.c
    src/process.c
    src/ui.c
    src/signals.c
)

target_include_directories(catch-em PRIVATE include)

target_link_libraries(catch-em ncurses)
