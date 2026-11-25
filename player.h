#ifndef UMBRA_PLAYER_H
#define UMBRA_PLAYER_H

#include "map.h"

struct Player {
    struct Position position;

    int hp;
    int max_hp;
    int attack;
    int defense;

    int level;
    int xp;
};

void initialize_player(
    struct Player *player,
    struct Position start
);
bool gain_experience(struct Player *player, int amount);

#endif