#include "map.h"
#include <stdio.h>

void draw_map(int player_row, int player_col) {
    enum { MAP_HEIGHT = 8, MAP_WIDTH = 8 };

        const char map[MAP_HEIGHT][MAP_WIDTH + 1] = {
            "########",
            "#......#",
            "#..#...#",
            "#..#...#",
            "#......#",
            "#......#",
            "#.....E#",
            "########"
        };

        for (int row = 0; row < MAP_HEIGHT; row++) {
            for (int col = 0; col < MAP_WIDTH; col++) {
                if (row == player_row && col == player_col) {
                    putchar('@');
                } else {
                    putchar(map[row][col]);
                }
            }
            putchar('\n');
        }
}