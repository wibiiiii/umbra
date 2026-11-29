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
        return false;
    }

    if (location->rooms_count < ENCOUNTERS_PER_LOCATION) {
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

static bool open_start_menu(struct GameState *game) {
    const char *message = "";

    while (true) {
        draw_start_menu(message);

        enum Input input = read_input();

        switch (input) {
            case INPUT_CHOICE_1:
                *game = (struct GameState){0};
                game->current_location = LOCATION_RUINS;

                if (!start_location(
                    &game->location,
                    game->encounters,
                    game->current_location
                )) {
                    message = "Could not generate a location. Try again.";
                    break;
                }

                initialize_player(
                    &game->player,
                    game->location.entrance
                );

                return true;

            case INPUT_CHOICE_2:
                if (load_game(game, "umbra.sav")) {
                    return true;
                }

                message = "Could not load the save. Start a new game or try again.";
                break;

            case INPUT_QUIT:
                return false;

            default:
                break;
        }
    }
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

static bool touches_bullet(
    const struct Position *soul,
    const struct Position bullets[],
    int bullet_count
) {
    for (int i = 0; i < bullet_count; i++) {
        if (soul->row == bullets[i].row &&
            soul->col == bullets[i].col) {
            return true;
        }
    }

    return false;
}

static bool uses_horizontal_bullets(enum EnemyType type) {
    return type == ENEMY_GREATER_DOG ||
           type == ENEMY_PAPYRUS ||
           type == ENEMY_UNDYNE;
}

static bool run_enemy_turn(
    struct Player *player,
    const struct Enemy *enemy
) {
    struct Position soul = {
        .row = ARENA_HEIGHT / 2,
        .col = ARENA_WIDTH / 2
    };

    enum { BULLET_COUNT = 5 };

    struct Position bullets[BULLET_COUNT];

    bool horizontal = uses_horizontal_bullets(enemy->type);

    for (int i = 0; i < BULLET_COUNT; i++) {
        if (horizontal) {
            bullets[i].row = rand() % ARENA_HEIGHT;
            bullets[i].col = -(i * 2);
        } else {
            bullets[i].row = -(i * 2);
            bullets[i].col = rand() % ARENA_WIDTH;
        }
    }

    int damage = enemy->attack - player->defense;

    if (damage < 1) {
        damage = 1;
    }

    int bullet_timer = 0;
    int protection = 0;
    bool quit_requested = false;

    nodelay(stdscr, TRUE);
    draw_arena(&soul, bullets, BULLET_COUNT, player->hp, false);

    for (int frame = 0; frame < 100 && player->hp > 0; frame++) {
        enum Input input = read_input();

        if (input == INPUT_QUIT) {
            quit_requested = true;
            break;
        }

        if (protection > 0) {
            protection--;
        }

        int next_row = soul.row;
        int next_col = soul.col;

        switch (input) {
            case INPUT_UP: next_row--;
                break;
            case INPUT_DOWN: next_row++;
                break;
            case INPUT_LEFT: next_col--;
                break;
            case INPUT_RIGHT: next_col++;
                break;
            default: break;
        }

        if (next_row >= 0 && next_row < ARENA_HEIGHT &&
            next_col >= 0 && next_col < ARENA_WIDTH) {
            soul.row = next_row;
            soul.col = next_col;
        }

        bool touched_bullet = touches_bullet(
            &soul, bullets, BULLET_COUNT
        );

        bullet_timer++;

        int movement_interval = horizontal ? 2 : 4;

        if (bullet_timer >= movement_interval) {
            bullet_timer = 0;

            for (int i = 0; i < BULLET_COUNT; i++) {
                if (horizontal) {
                    bullets[i].col++;

                    if (bullets[i].col >= ARENA_WIDTH) {
                        bullets[i].col = 0;
                        bullets[i].row = rand() % ARENA_HEIGHT;
                    }
                } else {
                    bullets[i].row++;

                    if (bullets[i].row >= ARENA_HEIGHT) {
                        bullets[i].row = 0;
                        bullets[i].col = rand() % ARENA_WIDTH;
                    }
                }
            }
        }
        if (touches_bullet(&soul, bullets, BULLET_COUNT)) {
            touched_bullet = true;
        }
        if (touched_bullet && protection == 0) {
            player->hp -= damage;

            if (player->hp < 0) {
                player->hp = 0;
            }

            protection = 20;
        }
        bool protected = protection > 0 && (protection / 2) % 2 == 0;
        draw_arena(&soul, bullets, BULLET_COUNT, player->hp, protected);
        napms(50);
    }

    nodelay(stdscr, FALSE);
    flushinp();

    return !quit_requested;
}

static int run_attack_bar(void) {
    int strength = 0;

    flushinp();
    nodelay(stdscr, TRUE);

    for (int marker = 0; marker < ATTACK_BAR_WIDTH; marker++) {
        draw_attack_bar(marker);

        for (int tick = 0; tick < 4; tick++) {
            enum Input input = read_input();

            if (input == INPUT_QUIT) {
                strength = -1;
                goto finished;
            }

            if (input == INPUT_CONFIRM) {
                int centre = ATTACK_BAR_WIDTH / 2;
                int distance = abs(marker - centre);

                if (distance <= 2) {
                    strength = 3;
                } else if (distance <= 6) {
                    strength = 2;
                } else {
                    strength = 1;
                }

                goto finished;
            }

            napms(20);
        }
    }

finished:
    nodelay(stdscr, FALSE);
    flushinp();

    return strength;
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

            case INPUT_FIGHT: {
                int strength = run_attack_bar();

                if (strength == -1) {
                    return BATTLE_QUIT;
                }

                int previous_hp = enemy->hp;

                fight_turn(player, enemy, strength);

                int damage = previous_hp - enemy->hp;

                draw_attack_result(player, enemy, strength, damage);

                if (read_input() == INPUT_QUIT) {
                    return BATTLE_QUIT;
                }

                break;
            }

            case INPUT_ACT:
                act_turn(player, enemy);
                break;

            case INPUT_SPARE:
                if (enemy->spareable) {
                    return BATTLE_SPARED;
                }
                break;

            default:
                continue;
        }

        if (enemy->hp > 0 && player->hp > 0) {
            if (!run_enemy_turn(player, enemy)) {
                return BATTLE_QUIT;
            }
        }
    }

    draw_battle(player, enemy);

    if (player->hp <= 0) {
        return BATTLE_LOST;
    }

    return BATTLE_WON;
}

static bool handle_encounter(
    const struct Location *location,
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
        if (encounter->enemy.type != ENEMY_TORIEL) {
            const struct Room *room =
                    &location->rooms[encounter->room_index];

            int enemy_row = room->row + room->height / 2;
            int enemy_col = room->col + room->width / 2;

            if (player->position.row != enemy_row ||
                player->position.col != enemy_col) {
                continue;
            }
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

    if (!terminal_init()) {
        puts("Could not initialize the terminal.");
        return 1;
    }

    if (!open_start_menu(&game)) {
        terminal_restore();
        return 0;
    }

    const char *message = "";
    int exit_code = 0;

    while (true) {
        draw_exploration(&game.location, &game.player, game.current_location, message, game.encounters,
                         ENCOUNTERS_PER_LOCATION);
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
                &game.location,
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

        if (!handle_encounter(&game.location, &game.player, game.encounters, current_room, false)) {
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
                nodelay(stdscr, FALSE);
                flushinp();

                clear_screen();

                attron(A_BOLD);
                addstr("=== UMBRA ===\n\n");
                attroff(A_BOLD);

                addstr("You made it through Waterfall!\n");
                addstr("Your journey is complete.\n\n");

                printw("Final level: %d\n", game.player.level);
                printw("Experience: %d\n", game.player.xp);
                printw("HP remaining: %d/%d\n\n",
                       game.player.hp,
                       game.player.max_hp);

                addstr("Thank you for playing!\n\n");
                addstr("Press SPACE to close.\n");

                refresh();

                while (read_input() != INPUT_CONFIRM) {
                    /* Wait for Space. */
                }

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
