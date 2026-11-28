#include "game.h"
#include "map.h"
#include "ui.h"
#include "player.h"
#include "combat.h"
#include "save.h"
#include "dialogue.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <curses.h>


static bool start_location(
    struct Location *location,
    struct Encounter encounters[],
    enum LocationType type
) {
    bool generated = false;

    for (int attempt = 0; attempt < 50; attempt++) {
        if (generate_location(location, 5)) {
            generated = true;
            break;
        }
    }

    if (!generated) {
        puts("Could not generate the location.");
        return false;
    }

    if (location->rooms_count < ENCOUNTERS_PER_LOCATION) {
        puts("At least two rooms are required.");
        return false;
    }

    switch (type) {
        case LOCATION_RUINS:
            encounters[0].enemy = create_enemy(ENEMY_NAPSTABLOOK);
            encounters[1].enemy = create_enemy(ENEMY_TORIEL);
            break;

        case LOCATION_SNOWDIN:
            encounters[0].enemy = create_enemy(ENEMY_GREATER_DOG);
            encounters[1].enemy = create_enemy(ENEMY_PAPYRUS);
            break;

        case LOCATION_WATERFALL:
            encounters[0].enemy = create_enemy(ENEMY_SHYREN);
            encounters[1].enemy = create_enemy(ENEMY_UNDYNE);
            break;

        default:
            return false;
    }

    encounters[0].room_index = rand() % location->rooms_count;

    int second_room = rand() % (location->rooms_count - 1);

    if (second_room >= encounters[0].room_index) {
        second_room++;
    }

    encounters[1].room_index = second_room;

    for (int i = 0; i < ENCOUNTERS_PER_LOCATION; i++) {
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
    int room_index,
    bool talk_requested
) {
    for (int i = 0; i < ENCOUNTERS_PER_LOCATION; i++) {
        struct Encounter *encounter = &encounters[i];

        if (room_index != encounter->room_index
            || encounter->status != ENCOUNTER_UNRESOLVED) {
            continue;
        }
        if (encounter->enemy.type == ENEMY_TORIEL) {
            if (!talk_requested) {
                return true;
            }

            enum DialogueResult dialogue = run_toriel_dialogue();

            if (dialogue != DIALOGUE_LEAVE) {
                return true;
            }
        } else if (talk_requested) {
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
            addstr("\nPress any key to continue.\n");
            refresh();
            read_input();
            return false;
        }

        if (result == BATTLE_SPARED) {
            encounter->status = ENCOUNTER_SPARED;
            printw("\nYou spared %s.\n", encounter->enemy.name);
        } else {
            encounter->status = ENCOUNTER_DEFEATED;
        }

        bool leveled_up = gain_experience(player, 10);

        addstr("\nYou gained 10 XP.\n");

        if (leveled_up) {
            printw("You reached level %d! HP restored to %d.\n",
                   player->level,
                   player->hp);
        }

        addstr("\nPress any key to continue.\n");
        refresh();
        read_input();

        return true;
    }

    return true;
}

static bool all_encounters_resolved(
    const struct Encounter encounters[]
) {
    for (int i = 0; i < ENCOUNTERS_PER_LOCATION; i++) {
        if (encounters[i].status == ENCOUNTER_UNRESOLVED) {
            return false;
        }
    }

    return true;
}

int run_game(void) {
    struct GameState game = {0};
    game.current_location = LOCATION_RUINS;


    if (!start_location(&game.location, game.encounters, game.current_location)) {
        return 1;
    }

    if (!terminal_init()) {
        puts("Could not initialize the terminal. "
            "Run Umbra in a Windows terminal.");
        return 1;
    }
    initialize_player(&game.player, game.location.entrance);

    const char *message = "";
    int exit_code = 0;

    while (true) {
        draw_exploration(&game.location, &game.player, game.current_location, message);
        message = "";
        int visible_room = find_room_at(
            &game.location,
            game.player.position.row,
            game.player.position.col
        );

        for (int i = 0; i < ENCOUNTERS_PER_LOCATION; i++) {
            const struct Encounter *encounter = &game.encounters[i];

            if (visible_room == encounter->room_index &&
                encounter->enemy.type == ENEMY_TORIEL &&
                encounter->status == ENCOUNTER_UNRESOLVED) {
                addstr("Toriel is here. Press T to talk.\n");
            }
        }

        refresh();

        enum Input input = read_input();

        if (input == INPUT_QUIT) {
            break;
        }
        if (input == INPUT_SAVE) {
            if (save_game(&game, "umbra.sav")) {
                message = "Game saved.";
            } else {
                message = "Could not save the game.";
            }

            continue;
        }
        if (input == INPUT_LOAD) {
            if (load_game(&game, "umbra.sav")) {
                message = "Game loaded.";
            } else {
                addstr("Loading failed. Press any key to continue.\n");
                refresh();
                read_input();
                message = "Could not load the save.";
            }

            continue;
        }
        if (input == INPUT_TALK) {
            int room_index = find_room_at(
                &game.location,
                game.player.position.row,
                game.player.position.col
            );

            if (!handle_encounter(
                &game.player,
                game.encounters,
                room_index,
                true
            )) {
                break;
            }

            continue;
        }

        int previous_room = find_room_at(
            &game.location,
            game.player.position.row,
            game.player.position.col
        );

        if (!handle_movement(&game.location, &game.player, input)) {
            continue;
        }

        int current_room = find_room_at(
            &game.location,
            game.player.position.row,
            game.player.position.col
        );

        if (current_room != previous_room) {
            message = current_room >= 0
                          ? "You entered a room."
                          : "You left the room.";
        }

        if (!handle_encounter(&game.player, game.encounters, current_room, false)) {
            break;
        }
        bool at_exit =
                game.player.position.row == game.location.exit.row
                && game.player.position.col == game.location.exit.col;

        if (at_exit) {
            if (!all_encounters_resolved(game.encounters)) {
                message = "Resolve both encounters before leaving.";
                continue;
            }

            if (game.current_location == LOCATION_WATERFALL) {
                clear_screen();
                addstr("You made it through Waterfall!\n");
                addstr("Thank you for playing Umbra.\n");
                addstr("\nPress any key to close.\n");
                refresh();
                read_input();
                break;
            }

            enum LocationType next_location;

            if (game.current_location == LOCATION_RUINS) {
                next_location = LOCATION_SNOWDIN;
            } else {
                next_location = LOCATION_WATERFALL;
            }

            if (!start_location(&game.location, game.encounters, next_location)) {
                addstr("\nPress any key to close.\n");
                refresh();
                read_input();

                exit_code = 1;
                break;
            }

            game.current_location = next_location;
            game.player.position = game.location.entrance;

            if (game.current_location == LOCATION_SNOWDIN) {
                message = "You entered Snowdin.";
            } else {
                message = "You entered Waterfall.";
            }
        }
    }

    terminal_restore();
    return exit_code;;
}
