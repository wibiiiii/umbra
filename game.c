#include "game.h"
#include "map.h"
#include "ui.h"

#include <stdbool.h>
#include <stdio.h>
int run_game(void) {
    struct Location location;

    if (!generate_location(&location, 5)) {
        puts("Could not generate the location.");
        return 1;
    }

    struct Position player = location.entrance;

    while (true) {

        int room_index = find_room_at(
            &location, player.row, player.col
        );
        if (room_index >= 0) {
            printf("\nROOM %d\n", room_index + 1);
            draw_room(&location.rooms[room_index], &player);
        } else {
            puts("\nLOCATION");
            draw_location(&location, &player);
        }
        puts("W/A/S/D + Enter to move. Q + Enter to quit.");

        enum Input input = read_input();

        if (input == INPUT_QUIT) {
            break;
        }

        int dr = 0;
        int dc = 0;

        switch (input) {
            case INPUT_UP:
                dr = -1;
                break;

            case INPUT_DOWN:
                dr = 1;
                break;

            case INPUT_LEFT:
                dc = -1;
                break;

            case INPUT_RIGHT:
                dc = 1;
                break;

            default:
                continue;
        }
        int previous_room = find_room_at(
            &location, player.row, player.col
        );

        bool moved = try_move_player(&location, &player, dr, dc);

        int current_room = find_room_at(
            &location, player.row, player.col
        );

        if (moved && current_room != previous_room) {
            if (current_room >= 0) {
                printf("You entered room %d.\n", current_room + 1);
            } else {
                puts("You left the room.");
            }
        }
    }
    draw_location(&location, &player);
    return 0;
}

