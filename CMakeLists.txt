cmake_minimum_required(VERSION 3.10)
project(termfm C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

find_package(Curses REQUIRED)
find_library(EXT2FS_LIBRARY ext2fs)

add_executable(termfm
    src/main.c
    src/ui.c
    src/panel.c
    src/fs.c
    src/ext2fs_wrapper.c
)

target_link_libraries(termfm
    ${CURSES_LIBRARIES}
    ${EXT2FS_LIBRARY}
)