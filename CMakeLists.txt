cmake_minimum_required(VERSION 4.4)
project(umbra C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(umbra
        main.c
        map.c map.h
        ui.c ui.h
        game.c game.h
        player.c player.h
        combat.c combat.h
        save.c save.h
        dialogue.c dialogue.h)
