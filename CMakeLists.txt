cmake_minimum_required(VERSION 3.18)
project(roguelike)

find_package(SDL3)
find_package(SDL3_image)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(roguelike)
target_sources(roguelike PRIVATE
    main.c
    src/level.c
)
target_link_libraries(roguelike PRIVATE SDL3_image::SDL3_image SDL3::SDL3 m)
