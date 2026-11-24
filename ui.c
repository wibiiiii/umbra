#include "ui.h"
#include <stdio.h>

void draw_location(const struct Location *location, const struct Position *player) {
    for (int row = 0; row < LOCATION_HEIGHT; row++) {
        for (int col = 0; col < LOCATION_WIDTH; col++) {
            if (row == player->row && col == player->col) {
                putchar('@');
            } else {
                putchar(location->tiles[row][col]);
            }

        }
        putchar('\n');
    }
}
void draw_room(const struct Room *room, const struct Position *player) {
    int player_row = player->row - room->row;
    int player_col = player->col - room->col;

    for (int row = 0; row < room->height; row++) {
        for (int col = 0; col < room->width; col++) {
            if (row == player_row && col == player_col) {
                putchar('@');
            } else {
                putchar(room->interior[row][col]);
            }
        }
        putchar('\n');
    }
}
enum Input read_input(void) {
    int command = getchar();

    if (command == EOF) {
        return INPUT_QUIT;
    }

    if (command == '\n') {
        return INPUT_NONE;
    }

    int remaining;
    while ((remaining = getchar()) != '\n' && remaining != EOF) {
    }
    switch (command) {
        case 'w':
        case 'W':
            return INPUT_UP;

        case 's':
        case 'S':
            return INPUT_DOWN;

        case 'a':
        case 'A':
            return INPUT_LEFT;

        case 'd':
        case 'D':
            return INPUT_RIGHT;

        case 'q':
        case 'Q':
            return INPUT_QUIT;

        default:
            return INPUT_NONE;
    }
}
