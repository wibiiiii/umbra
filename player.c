#include "player.h"

void initialize_player(
    struct Player *player,
    struct Position start
) {
    player->position = start;

    player->hp = 20;
    player->max_hp = 20;
    player->attack = 5;
    player->defense = 2;

    player->level = 1;
    player->xp = 0;
}
