#ifndef UMBRA_UI_H
#define UMBRA_UI_H

#include <stdbool.h>
#include "map.h"
#include "combat.h"
#include "player.h"

enum Input {
    INPUT_NONE,
    INPUT_UP,
    INPUT_DOWN,
    INPUT_LEFT,
    INPUT_RIGHT,
    INPUT_QUIT,
    INPUT_FIGHT,
    INPUT_ACT,
    INPUT_SPARE,
    INPUT_SAVE,
    INPUT_LOAD,
    INPUT_CHOICE_1,
    INPUT_CHOICE_2,
    INPUT_CHOICE_3,
    INPUT_TALK,
    INPUT_CONFIRM,
};

void draw_exploration(
    const struct Location *location,
    const struct Player *player,
    enum LocationType type,
    const char *message,
    const struct Encounter encounters[],
    int encounter_count
);
#define ARENA_HEIGHT 10
#define ARENA_WIDTH 30

void draw_arena(const struct Position *soul, const struct Position bullets[], int bullet_count, int hp, bool protected);

#define ATTACK_BAR_WIDTH 31

void draw_attack_bar(int marker);
void draw_attack_result(const struct Player *player,const struct Enemy *enemy,int strength,int damage);

bool terminal_init(void);

void terminal_restore(void);

void clear_screen(void);

enum Input read_input(void);

void draw_location(const struct Location *location, const struct Position *player, const struct Encounter encounters[], int encounter_count);

void draw_room(const struct Location *location, int room_index, const struct Position *player, const struct Encounter encounters[], int encounter_count);

void draw_battle(const struct Player *player, const struct Enemy *enemy);
void draw_start_menu(const char *message);
void draw_enemy_portrait(enum EnemyType type);


#endif
