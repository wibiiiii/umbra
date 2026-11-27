#ifndef UMBRA_SAVE_H
#define UMBRA_SAVE_H

#include <stdbool.h>
#include "game.h"

bool save_game(const struct GameState *game, const char *filename);
bool load_game(struct GameState *game, const char *filename);

#endif