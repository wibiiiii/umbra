cmake_minimum_required(VERSION 4.4)
project(umbra C)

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

if(NOT WIN32)
    message(FATAL_ERROR "This project currently uses the Windows console version of PDCurses.")
endif()

set(PDCURSES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/PDCurses")

file(GLOB PDCURSES_CORE_SOURCES CONFIGURE_DEPENDS
        "${PDCURSES_DIR}/pdcurses/*.c"
)

file(GLOB PDCURSES_WINDOWS_SOURCES CONFIGURE_DEPENDS
        "${PDCURSES_DIR}/wincon/*.c"
)

add_library(pdcurses STATIC
        ${PDCURSES_CORE_SOURCES}
        ${PDCURSES_WINDOWS_SOURCES}
)

target_include_directories(pdcurses PUBLIC
        "${PDCURSES_DIR}"
)

target_link_libraries(umbra PRIVATE pdcurses)