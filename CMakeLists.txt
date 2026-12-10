cmake_minimum_required(VERSION 3.20)
project(PlacaCaptura C)

set(CMAKE_C_STANDARD 11)

add_executable(PlacaCaptura
        main.c
        Window.c
)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

target_link_libraries(PlacaCaptura PRIVATE PkgConfig::SDL2)