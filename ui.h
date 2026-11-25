#ifndef UMBRA_UI_H
#define UMBRA_UI_H

#include "map.h"

enum Input {
    INPUT_NONE,
    INPUT_UP,
    INPUT_DOWN,
    INPUT_LEFT,
    INPUT_RIGHT,
    INPUT_QUIT
};
bool terminal_init(void);
void terminal_restore(void);
void clear_screen(void);
enum Input read_input(void);
void draw_location(const struct Location *location, const struct Position *player);
void draw_room( const struct Room *room, const struct Position *player);

#endif