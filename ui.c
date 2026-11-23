#include "ui.h"
#include <stdio.h>

void draw_location(const struct Location *location) {
    for (int row = 0; row < LOCATION_HEIGHT; row++) {
        for (int col = 0; col < LOCATION_WIDTH; col++) {
            putchar(location->tiles[row][col]);
        }
        putchar('\n');
    }
}
