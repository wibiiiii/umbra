#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

#define ANSI_HOME        "\x1b[H"
#define ANSI_CLEAR       "\x1b[2J"
#define ANSI_RESET       "\x1b[0m"
#define ANSI_HIDE_CURSOR "\x1b[?25l"
#define ANSI_SHOW_CURSOR "\x1b[?25h"

static HANDLE out_handle;
static DWORD original_mode;
static bool raw_enabled = false;

void clear_screen(void) {
    printf(ANSI_HOME ANSI_CLEAR);
}

void terminal_restore(void) {
    if (raw_enabled) {
        printf(ANSI_RESET ANSI_SHOW_CURSOR);
        fflush(stdout);
        SetConsoleMode(out_handle, original_mode);
        raw_enabled = false;
    }
}

bool terminal_init(void) {
    out_handle = GetStdHandle(STD_OUTPUT_HANDLE);
    if (!GetConsoleMode(out_handle, &original_mode)) return false;

    if (!SetConsoleMode(out_handle,
                        original_mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        return false;
                        }
    raw_enabled = true;
    atexit(terminal_restore);
    printf(ANSI_HIDE_CURSOR);
    return true;
}

enum Input read_input(void) {
    int c = _getch();

    if (c == 0 || c == 0xE0) {
        switch (_getch()) {
            case 72: return INPUT_UP;
            case 80: return INPUT_DOWN;
            case 75: return INPUT_LEFT;
            case 77: return INPUT_RIGHT;
            default: return INPUT_NONE;
        }
    }

    switch (c) {
        case 'w': case 'W': return INPUT_UP;
        case 's': case 'S': return INPUT_DOWN;
        case 'a': case 'A': return INPUT_LEFT;
        case 'd': case 'D': return INPUT_RIGHT;
        case 'q': case 'Q':
        case 3:             return INPUT_QUIT;
        default:            return INPUT_NONE;
    }
}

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
