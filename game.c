#include "game.h"
#include "map.h"
#include "ui.h"
#include "player.h"

#include <stdbool.h>
#include <stdio.h>
// int run_game(void) {
//     struct Location location;
//
//     if (!generate_location(&location, 5)) {
//         puts("Could not generate the location.");
//         return 1;
//     }
//
//     struct Player player;
//     initialize_player(&player, location.entrance);
//
//     while (true) {
//
//         int room_index = find_room_at(
//             &location, player.position.row, player.position.col
//         );
//         if (room_index >= 0) {
//             printf("\nROOM %d\n", room_index + 1);
//             draw_room(&location.rooms[room_index], &player.position);
//         } else {
//             puts("\nLOCATION");
//             draw_location(&location, &player.position);
//         }
//         puts("W/A/S/D + Enter to move. Q + Enter to quit.");
//
//         enum Input input = read_input();
//
//         if (input == INPUT_QUIT) {
//             break;
//         }
//
//         int dr = 0;
//         int dc = 0;
//
//         switch (input) {
//             case INPUT_UP:
//                 dr = -1;
//                 break;
//
//             case INPUT_DOWN:
//                 dr = 1;
//                 break;
//
//             case INPUT_LEFT:
//                 dc = -1;
//                 break;
//
//             case INPUT_RIGHT:
//                 dc = 1;
//                 break;
//
//             default:
//                 continue;
//         }
//         int previous_room = find_room_at(
//             &location, player.position.row, player.position.col
//         );
//
//         bool moved = try_move_player(&location, &player.position, dr, dc);
//
//         int current_room = find_room_at(
//             &location, player.position.row, player.position.col
//         );
//
//         if (moved && current_room != previous_room) {
//             if (current_room >= 0) {
//                 printf("You entered room %d.\n", current_room + 1);
//             } else {
//                 puts("You left the room.");
//             }
//         }
//     }
//     draw_location(&location, &player.position);
//     return 0;
// }
int run_game(void) {
    struct Location location;
    if (!generate_location(&location, 5)) {
        puts("Could not generate the location.");
        return 1;
    }

    struct Player player;
    initialize_player(&player, location.entrance);

    if (!terminal_init()) {
        puts("Warning: terminal is not interactive, Enter may be required.");
    }

    const char *message = "";

    while (true) {
        int previous_room = find_room_at(&location, player.position.row, player.position.col);

        clear_screen();
        if (previous_room >= 0) {
            printf("ROOM %d\n", previous_room + 1);
            draw_room(&location.rooms[previous_room], &player.position);
        } else {
            puts("LOCATION");
            draw_location(&location, &player.position);
        }
        printf("%s\n", message);
        puts("W/A/S/D or arrows to move, Q to quit.");
        fflush(stdout);                 // celý snímok naraz -> menej blikania
        message = "";

        enum Input input = read_input();
        if (input == INPUT_QUIT) break;

        int dr = 0, dc = 0;
        switch (input) {
            case INPUT_UP:    dr = -1; break;
            case INPUT_DOWN:  dr =  1; break;
            case INPUT_LEFT:  dc = -1; break;
            case INPUT_RIGHT: dc =  1; break;
            default: continue;
        }

        bool moved = try_move_player(&location, &player.position, dr, dc);
        int current_room = find_room_at(&location, player.position.row, player.position.col);

        if (moved && current_room != previous_room) {
            message = current_room >= 0 ? "You entered a room." : "You left the room.";
        }
    }

    terminal_restore();
    draw_location(&location, &player.position);
    return 0;
}

