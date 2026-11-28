cmake_minimum_required(VERSION 4.4)
project(umbra C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(PDCURSES_DIR "C:/Users/alisa/libraries/PDCurses-master")

add_executable(terminal_test terminal_test.c)

target_include_directories(terminal_test PRIVATE
        "${PDCURSES_DIR}"
)

target_link_libraries(terminal_test PRIVATE
        "${PDCURSES_DIR}/wincon/pdcurses.a"
)

add_executable(umbra
        main.c
        map.c map.h
        ui.c ui.h
        game.c game.h
        player.c player.h
        combat.c combat.h
        save.c save.h
        dialogue.c dialogue.h
)
target_include_directories(umbra PRIVATE
        "${PDCURSES_DIR}"
)

target_link_libraries(umbra PRIVATE
        "${PDCURSES_DIR}/wincon/pdcurses.a"
)
