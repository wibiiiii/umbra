#include "game.h"
#include "map.h"
#include "ui.h"
#include "player.h"
#include "combat.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define RUINS_ENCOUNTER_COUNT 2

static bool start_location(
    struct Location *location,
    struct Encounter encounters[]
) {
    if (!generate_location(location, 5)) {
        puts("Could not generate the location.");
        return false;
    }

    if (location->rooms_count < RUINS_ENCOUNTER_COUNT) {
        puts("At least two rooms are required.");
        return false;
    }

    encounters[0].enemy = create_enemy(ENEMY_NAPSTABLOOK);
    encounters[1].enemy = create_enemy(ENEMY_TORIEL);

    encounters[0].room_index = rand() % location->rooms_count;

    int second_room = rand() % (location->rooms_count - 1);

    if (second_room >= encounters[0].room_index) {
        second_room++;
    }

    encounters[1].room_index = second_room;

    for (int i = 0; i < RUINS_ENCOUNTER_COUNT; i++) {
        encounters[i].status = ENCOUNTER_UNRESOLVED;
    }

    return true;
}

static bool handle_movement(
    const struct Location *location,
    struct Player *player,
    enum Input input
) {
    int dr = 0;
    int dc = 0;

    switch (input) {
        case INPUT_UP:
            dr = -1;
            break;

        case INPUT_DOWN:
            dr = 1;
            break;

        case INPUT_LEFT:
            dc = -1;
            break;

        case INPUT_RIGHT:
            dc = 1;
            break;

        default:
            return false;
    }

    return try_move_player(location, &player->position, dr, dc);
}

static enum BattleResult run_battle(
    struct Player *player,
    struct Enemy *enemy
) {
    while (player->hp > 0 && enemy->hp > 0) {
        draw_battle(player, enemy);

        enum Input input = read_input();

        switch (input) {
            case INPUT_QUIT:
                return BATTLE_QUIT;

            case INPUT_FIGHT:
                fight_turn(player, enemy);
                break;

            case INPUT_ACT:
                act_turn(player, enemy);
                break;

            case INPUT_SPARE:
                if (enemy->spareable) {
                    return BATTLE_SPARED;
                }

                enemy_attack(player, enemy);
                break;

            default:
                break;
        }
    }

    draw_battle(player, enemy);

    if (player->hp <= 0) {
        return BATTLE_LOST;
    }

    return BATTLE_WON;
}

static bool handle_encounter(
    struct Player *player,
    struct Encounter encounters[],
    int room_index
) {
    for (int i = 0; i < RUINS_ENCOUNTER_COUNT; i++) {
        struct Encounter *encounter = &encounters[i];

        if (room_index != encounter->room_index
            || encounter->status != ENCOUNTER_UNRESOLVED) {
            continue;
        }

        enum BattleResult result = run_battle(
            player,
            &encounter->enemy
        );

        if (result == BATTLE_QUIT) {
            return false;
        }

        if (result == BATTLE_LOST) {
            puts("\nPress any key to close.");
            fflush(stdout);
            read_input();
            return false;
        }

        if (result == BATTLE_SPARED) {
            encounter->status = ENCOUNTER_SPARED;
            printf("\nYou spared %s.\n", encounter->enemy.name);
        } else {
            encounter->status = ENCOUNTER_DEFEATED;
        }

        bool leveled_up = gain_experience(player, 10);

        puts("\nYou gained 10 XP.");

        if (leveled_up) {
            printf("You reached level %d! HP restored to %d.\n",
                   player->level,
                   player->hp);
        }

        puts("\nPress any key to continue.");
        fflush(stdout);
        read_input();

        return true;
    }

    return true;
}

int run_game(void) {
    struct Location location;
    struct Encounter encounters[RUINS_ENCOUNTER_COUNT] = {0};

    if (!start_location(&location, encounters)) {
        return 1;
    }

    struct Player player;
    initialize_player(&player, location.entrance);

    if (!terminal_init()) {
        puts("Could not initialize the terminal. "
             "Run Umbra in a Windows terminal.");
        return 1;
    }

    const char *message = "";

    while (true) {
        draw_exploration(&location, &player, message);
        message = "";

        enum Input input = read_input();

        if (input == INPUT_QUIT) {
            break;
        }

        int previous_room = find_room_at(
            &location,
            player.position.row,
            player.position.col
        );

        if (!handle_movement(&location, &player, input)) {
            continue;
        }

        int current_room = find_room_at(
            &location,
            player.position.row,
            player.position.col
        );

        if (current_room != previous_room) {
            message = current_room >= 0
                ? "You entered a room."
                : "You left the room.";
        }

        if (!handle_encounter(&player, encounters, current_room)) {
            break;
        }
    }

    terminal_restore();
    return 0;
}