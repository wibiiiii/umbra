#include "game.h"
#include "map.h"
#include "ui.h"
#include "player.h"
#include "combat.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static enum BattleResult run_battle(
    struct Player *player,
    struct Enemy *enemy
) {
    while (player->hp > 0 && enemy->hp > 0) {
        draw_battle(player, enemy);

        enum Input input = read_input();

        switch (input) {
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

int run_game(void) {
    struct Location location;
    struct Player player;
    initialize_player(&player, location.entrance);
    struct Encounter encounters[2] = {0};

    encounters[0].enemy = create_enemy(ENEMY_NAPSTABLOOK);
    encounters[1].enemy = create_enemy(ENEMY_TORIEL);
    if (!generate_location(&location, 5)) {
        puts("Could not generate the location.");
        return 1;
    }
    if (location.rooms_count < 2) {
        puts("At least two rooms are required.");
        return 1;
    }
    player.position = location.entrance;

    encounters[0].room_index = rand() % location.rooms_count;

    int second_room = rand() % (location.rooms_count - 1);

    if (second_room >= encounters[0].room_index) {
        second_room++;
    }

    encounters[1].room_index = second_room;


    if (!terminal_init()) {
        puts("Could not initialize the terminal. Run Umbra in a Windows terminal.");
        return 1;
    }

    const char *message = "";

    while (true) {
        int previous_room = find_room_at(&location, player.position.row, player.position.col);

        clear_screen();
        if (previous_room >= 0) {
            printf("ROOM %d\n", previous_room + 1);
            draw_room(&location.rooms[previous_room], &player.position);
        } else {
            puts("LOCATION");
            draw_location(&location, &player.position);
        }
        printf("%s\n", message);
        puts("W/A/S/D or arrows to move, Q to quit.");
        fflush(stdout);
        message = "";

        enum Input input = read_input();
        if (input == INPUT_QUIT) break;

        int dr = 0, dc = 0;
        switch (input) {
            case INPUT_UP: dr = -1;
                break;
            case INPUT_DOWN: dr = 1;
                break;
            case INPUT_LEFT: dc = -1;
                break;
            case INPUT_RIGHT: dc = 1;
                break;
            default: continue;
        }

        bool moved = try_move_player(&location, &player.position, dr, dc);

        int current_room = find_room_at(&location, player.position.row, player.position.col);

        if (moved && current_room != previous_room) {
            message = current_room >= 0 ? "You entered a room." : "You left the room.";
        }

        for (int i = 0; i < 2; i++) {
            struct Encounter *encounter = &encounters[i];

            if (current_room != encounter->room_index
                || encounter->status != ENCOUNTER_UNRESOLVED) {
                continue;
            }

            enum BattleResult result = run_battle(
                &player,
                &encounter->enemy
            );

            if (result == BATTLE_QUIT) {
                terminal_restore();
                return 0;
            }

            if (result == BATTLE_LOST) {
                puts("\nPress any key to close.");
                fflush(stdout);
                read_input();

                terminal_restore();
                return 0;
            }

            if (result == BATTLE_SPARED) {
                encounter->status = ENCOUNTER_SPARED;
                printf("\nYou spared %s.\n", encounter->enemy.name);
            } else {
                encounter->status = ENCOUNTER_DEFEATED;
            }

            puts("\nPress any key to continue.");
            fflush(stdout);
            read_input();

            break;
        }

        bool leveled_up = gain_experience(&player, 10);

        puts("\nYou gained 10 XP.");

        if (leveled_up) {
            printf("You reached level %d! HP restored to %d.\n",
                   player.level,
                   player.hp);
        }
        
        puts("\nPress any key to continue.");
        fflush(stdout);
        read_input();
    }
    terminal_restore();
    return 0;
}
