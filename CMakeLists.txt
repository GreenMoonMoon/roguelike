cmake_minimum_required(VERSION 3.18)
project(sandbox)

# sanbox
add_executable(sandbox)
target_sources(sandbox PRIVATE main.c)
target_link_libraries(sandbox PRIVATE raylib m GL pthread dl)

# tetromino
add_executable(tetromino)
target_sources(tetromino PRIVATE src/tetromino/tetromino.c)
target_link_libraries(tetromino PRIVATE raylib m GL pthread dl)
