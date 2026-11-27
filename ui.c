#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

#include "game.h"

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
        case 'f': case 'F': return INPUT_FIGHT;
        case 'c': case 'C': return INPUT_ACT;
        case 'p': case 'P': return INPUT_SPARE;
        case 'l': case 'L': return INPUT_LOAD;
        case 't': case 'T': return INPUT_TALK;
        case '1':           return INPUT_CHOICE_1;
        case '2':           return INPUT_CHOICE_2;
        case '3':           return INPUT_CHOICE_3;
        case 'q': case 'Q':
        case 3:             return INPUT_QUIT;
        case 19:            return INPUT_SAVE;
        default:            return INPUT_NONE;
    }
}
static const char *location_name(enum LocationType type) {
    switch (type) {
        case LOCATION_RUINS:     return "Ruins";
        case LOCATION_SNOWDIN:   return "Snowdin";
        case LOCATION_WATERFALL: return "Waterfall";
        default:                return "Unknown location";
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
void draw_battle(
    const struct Player *player,
    const struct Enemy *enemy
) {
    clear_screen();

    printf("=== %s ===\n\n", enemy->name);
    printf("Your level: %d | XP: %d\n", player->level, player->xp);
    printf("Enemy HP: %d\n", enemy->hp);
    printf("Your HP: %d/%d\n\n", player->hp, player->max_hp);

    if (player->hp <= 0) {
        puts("You were defeated.");
    } else if (enemy->hp <= 0) {
        puts("You won!");
    } else {
        puts("F - Fight");
        printf("C - %s\n", enemy->act_name);
        puts("P - Spare");
        puts("Q - Quit game");

        printf("\n%s progress: %d/%d\n",
               enemy->act_name,
               enemy->act_progress,
               enemy->acts_required);

        if (enemy->spareable) {
            printf("%s is ready to be spared.\n", enemy->name);
        }
    }

    fflush(stdout);
}

void draw_exploration(
    const struct Location *location,
    const struct Player *player,
    enum LocationType type,
    const char *message
) {
    int room_index = find_room_at(
        location, player->position.row, player->position.col
    );

    clear_screen();
    printf("=== %s ===\n", location_name(type));

    if (room_index >= 0) {
        printf("ROOM %d\n", room_index + 1);
        draw_room(&location->rooms[room_index], &player->position);
    } else {
        draw_location(location, &player->position);
    }

    printf("%s\n", message);
    puts("W/A/S/D or arrows: move | Ctrl+S: save | L: load | Q: quit");
    fflush(stdout);
}
