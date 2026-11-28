#ifndef UMBRA_COMBAT_H
#define UMBRA_COMBAT_H
#include <stdbool.h>
#include "player.h"

enum EnemyType {
    ENEMY_NAPSTABLOOK,
    ENEMY_TORIEL,
    ENEMY_GREATER_DOG,
    ENEMY_PAPYRUS,
    ENEMY_SHYREN,
    ENEMY_UNDYNE
};
struct Enemy {
    enum EnemyType type;
    char name[32];

    int hp;
    int attack;
    int defense;

    int act_progress;
    bool spareable;
    char act_name[32];
    int acts_required;
};
enum EncounterStatus {
    ENCOUNTER_UNRESOLVED,
    ENCOUNTER_DEFEATED,
    ENCOUNTER_SPARED
};

struct Encounter {
    struct Enemy enemy;
    int room_index;
    enum EncounterStatus status;
};
void enemy_attack(struct Player *player, const struct Enemy *enemy);
void act_turn(struct Player *player, struct Enemy *enemy);
int calculate_damage(int attack, int defense);
struct Enemy create_enemy(enum EnemyType type);
void fight_turn(struct Player *player,struct Enemy *enemy,int strength);
#endif