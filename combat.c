#include "combat.h"

#include <string.h>
#include "player.h"

int calculate_damage(int attack, int defense) {
    int damage = attack - defense;

    if (damage < 1) {
        damage = 1;
    }

    return damage;
}

void enemy_attack(struct Player *player, const struct Enemy *enemy) {
    if (player->hp <= 0 || enemy->hp <= 0) {
        return;
    }

    int damage = calculate_damage(enemy->attack, player->defense);

    player->hp -= damage;

    if (player->hp < 0) {
        player->hp = 0;
    }
}

void fight_turn(
    struct Player *player,
    struct Enemy *enemy,
    int strength
) {
    if (player->hp <= 0 || enemy->hp <= 0 ||
        strength < 1 || strength > 3) {
        return;
        }

    int damage = player->attack - enemy->defense;

    if (damage < 1) {
        damage = 1;
    }

    if (strength == 1) {
        damage /= 2;
    } else if (strength == 3) {
        damage *= 2;
    }

    if (damage < 1) {
        damage = 1;
    }

    enemy->hp -= damage;

    if (enemy->hp < 0) {
        enemy->hp = 0;
    }
}
void act_turn(struct Player *player, struct Enemy *enemy) {
    if (player->hp <= 0 || enemy->hp <= 0) {
        return;
    }

    if (enemy->act_progress < enemy->acts_required) {
        enemy->act_progress++;
    }

    enemy->spareable =
        enemy->act_progress >= enemy->acts_required;

}

struct Enemy create_enemy(enum EnemyType type) {
    struct Enemy enemy = {0};
    enemy.type = type;

    switch (type) {
        case ENEMY_NAPSTABLOOK:
            strcpy(enemy.name, "Napstablook");
            enemy.hp = 12;
            enemy.attack = 3;
            enemy.defense = 1;
            strcpy(enemy.act_name, "Cheer");
            enemy.acts_required = 2;
            break;

        case ENEMY_TORIEL:
            strcpy(enemy.name, "Toriel");
            enemy.hp = 20;
            enemy.attack = 4;
            enemy.defense = 2;
            strcpy(enemy.act_name, "Talk");
            enemy.acts_required = 3;
            break;

        case ENEMY_GREATER_DOG:
            strcpy(enemy.name, "Greater Dog");
            enemy.hp = 18;
            enemy.attack = 5;
            enemy.defense = 2;
            strcpy(enemy.act_name, "Pet");
            enemy.acts_required = 3;
            break;

        case ENEMY_PAPYRUS:
            strcpy(enemy.name, "Papyrus");
            enemy.hp = 25;
            enemy.attack = 6;
            enemy.defense = 3;
            strcpy(enemy.act_name, "Compliment");
            enemy.acts_required = 3;
            break;

        case ENEMY_SHYREN:
            strcpy(enemy.name, "Shyren");
            enemy.hp = 20;
            enemy.attack = 6;
            enemy.defense = 2;
            strcpy(enemy.act_name, "Hum");
            enemy.acts_required = 2;
            break;

        case ENEMY_UNDYNE:
            strcpy(enemy.name, "Undyne");
            enemy.hp = 35;
            enemy.attack = 8;
            enemy.defense = 4;
            strcpy(enemy.act_name, "Appeal");
            enemy.acts_required = 3;
            break;
    }

    return enemy;
}