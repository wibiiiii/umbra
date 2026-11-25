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
bool gain_experience(struct Player *player, int amount) {
    if (amount <= 0) {
        return false;
    }

    player->xp += amount;

    bool leveled_up = false;

    while (player->level < 5 && player->xp >= player->level * 10) {
        player->level++;

        player->max_hp += 5;
        player->attack += 1;
        player->defense += 1;

        player->hp = player->max_hp;

        leveled_up = true;
    }

    return leveled_up;
}
