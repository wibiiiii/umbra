#include "ui.h"

#include <curses.h>
#include <stdlib.h>

#include "game.h"
#include "map.h"

static bool terminal_initialized = false;

enum UiColor {
    UI_WALL = 1,
    UI_PLAYER,
    UI_DOOR,
    UI_EXIT,
    UI_RUINS,
    UI_SNOWDIN,
    UI_WATERFALL,
    UI_WATERFALL_TITLE
};

static int location_wall_color = UI_WALL;
static bool colors_enabled = false;
static const char *toriel[] = {
    "              =.:=::=         -.:=::=             ",
    "             - *@* ::         -. +@- :            ",
    "             - *@@+:+%%%%%%%%%-.+%@- :            ",
    "           -::=:=++*@@@+@@@+%@@+++=-=-.-          ",
    "         =.:+%@%####*==#@@@#+=#####%@%#::=        ",
    "          :@@@%@%#++++@@@@@@@+*++*%%%@@@.         ",
    "          @@@@-*%%*:-:=#@@@#+:=.*%%-+@@@*         ",
    "       : *@@@@-*#==++%@*@@@*=*@#==*-+@@@%* :      ",
    "         @@@@@-+%%#*:=@@@@@@=:@@##%:+@@@@@        ",
    "         @@@@@- +@@@@@@@@@@@@@@@@@* +@@@@@        ",
    "         @@@@@*::*@@@@@@@@@@@@@@@#--#@@@@@        ",
    "         @@@@@@- -@@@@@+@@@+%@@@@+ *@@@@@@        ",
    "          @@@@@-  :#%++@@@@@*+@*:  *@@@@*         ",
    "    --    @@@@@@+  -##=+   +=#+:  -@@@@@*    :-   ",
    "  -.  @+   @@@@@+    :+++++++:    -@@@@@   +@+  :+",
    "::-%@@*    :+**-.                 .+***:    *%@%+:",
    "=%@@@@     ======:               :======     *@@@%",
    "*@@@#:   -+::::::-+=-----------=+-::::::=-   .@@@@ "
};
static const char *napstablook[] = {
    "                ",
    "  * #@@@@@@@*-  ",
    " -#@@@@@@@@@@#- ",
    ".%@%**#@@#**@@*:",
    " @@#.:+@@--.@@%.",
    " @@#-++@@-#:@@%.",
    " @@#.:+@@--.@@%.",
    " @@@##%@@###@@%.",
    " @@@@@@@@@@@@@%.",
    " @@@@@@@@@@@@@%.",
    " @@@@@@@@@@@@@%.",
    " @@@@@@@@@@@@@%.",
    " @@@@@@@@@@@@@%.",
    " @@@%#@@@#%@@@%."
};
static const char *greater_dog[] = {
    "                                                                             =:        ",
    "                                              ..     ..                    .*=.        ",
    "                                             .+%+: .+%*.                  :#@@+.       ",
    "                                            .+@@@%%%@@@*:                 *@@@@-       ",
    "                                            =@@#*@@##@@@+                =%@@@@%-      ",
    "                                           -%@@%+-=%#@@@+               =%*%@*#@%:     ",
    "                                         .+%@@@%#*#*%@@@*:             :#@#+-##%@-     ",
    "                  .=+%%%%%%#=-        .=+@@@@@@@@@@@@@@@@#==:   :=*%%= +@@@*#*#@@@-    ",
    "                +%%@@@@@@@@@@@%-    -%@@@@@@@@@@@@@@@@@@@@@@@%*: -#@= +@@@@@@@@@@@*.   ",
    "             .+%@@@@@@@@@@@@@@@%-   -@@@@@@@@@@@@@@@@@@@@@@@@@@=  +@= +@=.-%@@*:.*@-   ",
    "            :@@@%+@@@@@@@@@@@@@@*    -@@@@@@@@@@@@@@@@@@@@@@@@+   +@= +=   *@@-   *-   ",
    "           .@@@@@@@@@@@@@@@@@@@@@*    .+@@@@@@@@@@@@@@@@@@@@#:    +@= ::   *@@-   -:-. ",
    "          .+@@@@@@@@@@@@@@@@@@@@@*      .=*@@@@@@@@@@@@@@@#:     -#@@#:+=  *@@- *--#@- ",
    "          :@@@@@@@@@@@@@@@@@@@%*@*  .       :=+%%%%%%%*=:        +@@@@@@=  *-*- *@@@@*.",
    "          :@@@@@@@@@@@@@@@@@@@%@@+ -%=.                      .-:-%@@@@@%-  *-*- *@@@@@:",
    "          :@@@@@@@@@@@@@@@@@@%*@* =@@@%=..                 .-#@#=*%@@%%-   *-*- :-*@@+.",
    "          .=@@@@@@@@@@@@@@@%*@@%:-@@@@@@@%*=:::.      .::=*#@@@@#-=#+.     *-*-    :+: "
};
static const char *papyrus[] = {
    "                                 :==========.",
    "                              -#@@@@@@@@@@@%+.",
    "                            :+#%@@@@@@@@@@@@@%=.",
    "                          .*@#*=+%@@@@@@@@@@@@@#:",
    "                          .@@@@- -*%@@@#######%@-",
    "                          .@@@@- *%#@@%**. +**%@-",
    "                          .@@@@- *@@@@@@@. #@@@@-",
    "                          .+%@+++%@#*@@%++++%:-#-",
    "                          .@.-%@@@* :*@@@@@@:##-",
    "                           :#-%@@@#+*=@@@@@#.%-",
    "                            : *%@@@@@@@@@@*. %-",
    "                               :-----:--:=#. %-",
    "                     ... .     *@--@*.@% %%. %-   .:++++++.",
    "                   :#@@%+=      :..=:.=- -   %--+==+*#=+:++++-.",
    "                   =@@@@#                   -%-  .*%= .+=++=+#@*-",
    "                    +@@@%=      -.-=-#:# ==#@: :*%*. +%%%%%%=:.=**=-  =====++=:",
    "              -==.  -#@@@@%=   *%+=======%@*: +@#=:+%@@@@@@@@%= :#@@%%@*+:    +=",
    "           -%%@@- :. -#@@@@@%- ............ :#@%:.+@@@@@@@@@@@%- -##*..      --.",
    "         .*@@@@#: *%=..=%@@@@@#*=:.   ::::**%@%=.-@@@@@@@@@@@@@=",
    "        :#@@@@@. =%@@%+..-#@@@@@@@%**#@@@@@##+*%-:%@@@@@@@@@@@@=",
    "        -@@@@@@. *@@@@@%+ .@@+%@@@@@@@@@@==+*%@@- =@@@@@@@@@@@*.",
    "        -@@@@@@. -%@@@@@@@.+%++#*#@@#++++%@@@@@@@* :+@@@@@@@@*:",
    "         :@@@@@+. -*@@@@@@%++%.-#*++++%++++%@@@@@@#- .++++++."
};
static const char *shyren[] = {
    "                                                --==-",
    "                                      -=..  .+.",
    "                                     :+.     .# -+*.",
    "                               .====.==.===:  =:#*%-",
    "                               =    --.+.     .-=+.",
    "                               .==#%#=:.=+*=..",
    "                             -+*@@#..#@@+.=-*+-.",
    "                           --.=@%--.-+@@@*+%=:==-",
    "                          =- :#%=*=%@*+%@@*+@+:=---.",
    "                         =- :%@+==#@%#*+@@@*:%%:=-:#+.  .=-",
    "                        :=. *%@-##=- =@*=#@@@-%=.*.=@@*#@@%",
    "                        -= .#=#.  -- =@@= =%@%=: :+ #@@@@@:",
    "                        -= .#== .=+:*@@@@+-.-%@= :+ ##-=*+",
    "                        -= .#==+*%#@@@@@@@%%#*+* :+ #*=+#@+",
    "                        -= .#==#@@++*#-=#:--%@@- :+ #%=-+%#",
    "                       .+. .#.+:#@@@+:   =#@@*: .*+-.",
    "                       :*  .# := :=%%%%%%%*=...--.",
    "                       :*  .#  +.  ..===.  ..:-.",
    "                       .+: .#  .+.+@@@@@@%**@**=",
    "                        -=  *. .++@@@@@@@@@*+@@@*.==#####.",
    "                        -=  :#:-=+@@@@@@@@@@:%@**@@@@@#=%:",
    "                         :===**:+@@@@@@@@@@@:%@+*@@#-::*=",
    "                              -%@@@@@@@@@@#*%@@@+*#+-=*:"
};
static const char *undyne[] = {
    "                   .=--..",
    "             .:.    .*@@#==-",
    "             =#@@@%%##*@@@@@%+*=.",
    "               .=++%@@@@@@@@@@@@@*=.  ::::::                                  .:",
    "                    :+#%@@@**+@@@#-.=%@@@@@@%*:      .                .:-=+*##*+",
    "                   --+#*%##=%=*++::+@@@@@@@@@@#= =:  +         .-=+##%#*=-:",
    "                            #:+  :+:.*@@@@@@#+=+%*..=#-..-=+*%%#*+-:.",
    "                           :%:.-:.-----*@@#--*@@@#:*%%%%#*=-:.",
    "                       .%- .:%--=-=  +--*%=-:%@@@@%**=.     .",
    "                       .%=:  # :--%=-=.-@@+  .=#@@+.--     *#",
    "                =++.   :*-= -+#:.-@@*+#@@@@%++#%+++%*=    -+#",
    "                :+.--. +- =. -+--.*+*%@####@%#*#:-::#-   :==-    .=:",
    "                 .+..-:+- .+..--  :#%=:+ -#:-*@=  .*:.  :+.+-  :--=-",
    "           -*==-- .+: .*-   * ..   :+%==-==+@%=    :   -+. +---: +-",
    "            :=-..===.       -=       :##+++#-        .--   ++.  +:  .:..",
    "              .-:            :=: ::-+-       -:.     =:        *====-:++",
    "                :--:..         -#@-. ::    :--.:-+---              ---.",
    "                   :*=-.        .:+=:         .-*%*:            .-=.",
    "                     ==+==--:     :=*=----..=**:          .:==#-:",
    "                       .-==++===*=:   -::::=   --    :====++=-",
    "                        =.  -%%+. .    :=#=.    .+****----:. -.",
};

void clear_screen() {
    erase();
}

void terminal_restore() {
    if (terminal_initialized) {
        endwin();
        terminal_initialized = false;
    }
}

bool terminal_init() {
    if (terminal_initialized) {
        return true;
    }

    if (initscr() == NULL) {
        return false;
    }

    terminal_initialized = true;

    raw();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    if (has_colors() && start_color() != ERR) {
        init_pair(UI_WALL, COLOR_BLUE, COLOR_BLACK);
        init_pair(UI_PLAYER, COLOR_RED, COLOR_BLACK);
        init_pair(UI_DOOR, COLOR_YELLOW, COLOR_BLACK);
        init_pair(UI_EXIT, COLOR_GREEN, COLOR_BLACK);
        init_pair(UI_RUINS, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(UI_SNOWDIN, COLOR_WHITE, COLOR_BLACK);
        init_pair(UI_WATERFALL, COLOR_CYAN, COLOR_BLACK);
        init_pair(UI_WATERFALL_TITLE, COLOR_BLUE, COLOR_BLACK);

        colors_enabled = true;
    }

    if (atexit(terminal_restore) != 0) {
        terminal_restore();
        return false;
    }

    return true;
}

enum Input read_input() {
    refresh();
    int c = getch();

    switch (c) {
        case KEY_UP:
        case 'w':
        case 'W':
            return INPUT_UP;

        case KEY_DOWN:
        case 's':
        case 'S':
            return INPUT_DOWN;

        case KEY_LEFT:
        case 'a':
        case 'A':
            return INPUT_LEFT;

        case KEY_RIGHT:
        case 'd':
        case 'D':
            return INPUT_RIGHT;

        case 'f':
        case 'F': return INPUT_FIGHT;
        case 'c':
        case 'C': return INPUT_ACT;
        case 'p':
        case 'P': return INPUT_SPARE;
        case 'l':
        case 'L': return INPUT_LOAD;
        case 't':
        case 'T': return INPUT_TALK;

        case '1': return INPUT_CHOICE_1;
        case '2': return INPUT_CHOICE_2;
        case '3': return INPUT_CHOICE_3;

        case 'q':
        case 'Q':
        case 3:
            return INPUT_QUIT;

        case 19:
            return INPUT_SAVE;
        case ' ':
            return INPUT_CONFIRM;

        default:
            return INPUT_NONE;
    }
}

static const char *location_name(enum LocationType type) {
    switch (type) {
        case LOCATION_RUINS: return "Ruins";
        case LOCATION_SNOWDIN: return "Snowdin";
        case LOCATION_WATERFALL: return "Waterfall";
        default: return "Unknown location";
    }
}

static void draw_tile(char tile) {
    int color = 0;

    switch (tile) {
        case '#':
            color = location_wall_color;
            break;

        case '@':
            color = UI_PLAYER;
            break;

        case 'D':
            color = UI_DOOR;
            break;

        case 'I':
        case 'O':
            color = UI_EXIT;
            break;
        case '!':
        case 'T':
            color = UI_DOOR;
            break;

        default:
            break;
    }

    if (colors_enabled && color != 0) {
        attron(COLOR_PAIR(color));
    }

    addch(tile);

    if (colors_enabled && color != 0) {
        attroff(COLOR_PAIR(color));
    }
}

void draw_arena(
    const struct Position *soul,
    const struct Position bullets[],
    int bullet_count,
    int hp,
    bool protected
) {
    clear_screen();

    printw("Enemy turn | HP: %d\n", hp);
    printw("Dodge with WASD or arrows. Q to quit game.\n\n");

    for (int row = 0; row < ARENA_HEIGHT + 2; row++) {
        for (int col = 0; col < ARENA_WIDTH + 2; col++) {
            bool border =
                    row == 0 || row == ARENA_HEIGHT + 1 ||
                    col == 0 || col == ARENA_WIDTH + 1;

            bool has_bullet = false;

            for (int i = 0; i < bullet_count; i++) {
                if (row == bullets[i].row + 1 &&
                    col == bullets[i].col + 1) {
                    has_bullet = true;
                    break;
                }
            }

            if (border) {
                addch('#');
            } else if (row == soul->row + 1 && col == soul->col + 1) {
                if (protected) {
                    attron(A_REVERSE);
                }
                draw_tile('@');

                if (protected) {
                    attroff(A_REVERSE);
                }
            } else if (has_bullet) {
                addch('*');
            } else {
                addch(' ');
            }
        }

        addch('\n');
    }

    refresh();
}

static char enemy_marker_at(
    const struct Location *location,
    const struct Encounter encounters[],
    int encounter_count,
    int row,
    int col
) {
    for (int i = 0; i < encounter_count; i++) {
        const struct Encounter *encounter = &encounters[i];

        if (encounter->status != ENCOUNTER_UNRESOLVED) {
            continue;
        }

        int index = encounter->room_index;

        if (index < 0 || index >= location->rooms_count) {
            continue;
        }

        const struct Room *room = &location->rooms[index];

        int enemy_row = room->row + room->height / 2;
        int enemy_col = room->col + room->width / 2;

        if (row == enemy_row && col == enemy_col) {
            return encounter->enemy.type == ENEMY_TORIEL ? 'T' : '!';
        }
    }

    return '\0';
}

void draw_location(
    const struct Location *location,
    const struct Position *player,
    const struct Encounter encounters[],
    int encounter_count
) {
    for (int row = 0; row < LOCATION_HEIGHT; row++) {
        for (int col = 0; col < LOCATION_WIDTH; col++) {
            char marker = enemy_marker_at(
                location, encounters, encounter_count, row, col
            );

            if (row == player->row && col == player->col) {
                draw_tile('@');
            } else if (marker != '\0') {
                draw_tile(marker);
            } else {
                draw_tile(location->tiles[row][col]);
            }
        }

        addch('\n');
    }
}

void draw_room(
    const struct Location *location,
    int room_index,
    const struct Position *player,
    const struct Encounter encounters[],
    int encounter_count
) {
    const struct Room *room = &location->rooms[room_index];

    for (int row = 0; row < room->height; row++) {
        for (int col = 0; col < room->width; col++) {
            int global_row = room->row + row;
            int global_col = room->col + col;

            char marker = enemy_marker_at(
                location, encounters, encounter_count,
                global_row, global_col
            );

            if (global_row == player->row &&
                global_col == player->col) {
                draw_tile('@');
            } else if (marker != '\0') {
                draw_tile(marker);
            } else {
                draw_tile(room->interior[row][col]);
            }
        }

        addch('\n');
    }
}

static void draw_hp_bar(int hp, int max_hp) {
    const int width = 20;
    int filled = 0;

    if (max_hp > 0) {
        filled = (int) ((double) hp / max_hp * width);
    }

    if (filled < 0) filled = 0;
    if (filled > width) filled = width;

    printw("HP %d/%d [", hp, max_hp);

    int color = UI_EXIT; /* Green */

    if (max_hp > 0 && hp <= max_hp / 4) {
        color = UI_PLAYER; /* Red */
    }

    if (colors_enabled) {
        attron(COLOR_PAIR(color));
    }

    for (int i = 0; i < width; i++) {
        addch(i < filled ? '#' : '-');
    }

    if (colors_enabled) {
        attroff(COLOR_PAIR(color));
    }

    addstr("]\n");
}

static void draw_action(const char *label, bool highlighted) {
    if (highlighted) {
        attron(A_BOLD);

        if (colors_enabled) {
            attron(COLOR_PAIR(UI_DOOR)); /* Yellow */
        }
    }

    printw("[ %s ]", label);

    if (highlighted) {
        attroff(A_BOLD);

        if (colors_enabled) {
            attroff(COLOR_PAIR(UI_DOOR));
        }
    }
}

void draw_battle(
    const struct Player *player,
    const struct Enemy *enemy
) {
    clear_screen();

    attron(A_BOLD);
    printw("=== %s ===\n\n", enemy->name);
    attroff(A_BOLD);

    draw_enemy_portrait(enemy->type);

    printw("Enemy HP: %d\n\n", enemy->hp);

    printw("LV %d | XP %d\n", player->level, player->xp);
    draw_hp_bar(player->hp, player->max_hp);
    addch('\n');

    if (player->hp <= 0) {
        addstr("You were defeated.\n");
    } else if (enemy->hp <= 0) {
        addstr("You won!\n");
    } else {
        draw_action("F: FIGHT", false);
        addstr("  ");
        draw_action("C: ACT", false);
        addstr("  ");
        draw_action("P: SPARE", enemy->spareable);
        addstr("\n\n");

        printw(
            "ACT: %s (%d/%d)\n",
            enemy->act_name,
            enemy->act_progress,
            enemy->acts_required
        );

        if (enemy->spareable) {
            addstr("Your opponent is ready to be spared.\n");
        }

        addstr("Q: Quit game\n");
    }

    refresh();
}

static int apply_location_theme(enum LocationType type) {
    switch (type) {
        case LOCATION_RUINS:
            location_wall_color = UI_RUINS;
            return UI_RUINS;

        case LOCATION_SNOWDIN:
            location_wall_color = UI_SNOWDIN;
            return UI_WATERFALL;

        case LOCATION_WATERFALL:
            location_wall_color = UI_WATERFALL;
            return UI_WATERFALL_TITLE;

        default:
            location_wall_color = UI_WALL;
            return UI_WALL;
    }
}

void draw_exploration(
    const struct Location *location,
    const struct Player *player,
    enum LocationType type,
    const char *message,
    const struct Encounter encounters[],
    int encounter_count
) {
    int room_index = find_room_at(
        location, player->position.row, player->position.col
    );

    clear_screen();

    int heading_color = apply_location_theme(type);

    if (colors_enabled) {
        attron(COLOR_PAIR(heading_color));
    }

    attron(A_BOLD);
    printw("=== %s ===\n", location_name(type));
    attroff(A_BOLD);

    if (colors_enabled) {
        attroff(COLOR_PAIR(heading_color));
    }
    printw(
        "HP: %d/%d | LV: %d | XP: %d\n",
        player->hp,
        player->max_hp,
        player->level,
        player->xp
    );

    if (room_index >= 0) {
        printw("ROOM %d\n", room_index + 1);

        draw_room(
            location, room_index, &player->position,
            encounters, encounter_count
        );
    } else {
        draw_location(
            location, &player->position,
            encounters, encounter_count
        );
    }

    printw("%s\n", message);
    addstr("W/A/S/D or arrows: move | Ctrl+S: save | L: load | Q: quit\n");
    refresh();
}

void draw_attack_bar(int marker) {
    clear_screen();

    addstr("FIGHT\n");
    addstr("Press SPACE when the marker reaches the centre.\n");
    addstr("Q to quit.\n\n");

    int centre = ATTACK_BAR_WIDTH / 2;

    /* A target indicator above the centre. */
    for (int col = 0; col < centre + 1; col++) {
        addch(' ');
    }
    addstr("v\n");

    addch('[');

    for (int col = 0; col < ATTACK_BAR_WIDTH; col++) {
        if (col == marker) {
            addch('|');
        } else if (abs(col - centre) <= 2) {
            addch('=');
        } else {
            addch('-');
        }
    }

    addstr("]\n");
    refresh();
}

void draw_attack_result(
    const struct Player *player,
    const struct Enemy *enemy,
    int strength,
    int damage
) {
    draw_battle(player, enemy);

    addch('\n');

    switch (strength) {
        case 0:
            addstr("Miss! You waited too long.\n");
            break;

        case 1:
            addstr("Weak hit.\n");
            break;

        case 2:
            addstr("Good hit!\n");
            break;

        case 3:
            addstr("Perfect hit!\n");
            break;
    }

    printw("You dealt %d damage.\n", damage);
    addstr("Press any key to continue.\n");
    refresh();
}

void draw_start_menu(const char *message) {
    clear_screen();

    addstr("=== UMBRA ===\n\n");
    addstr("1. New game\n");
    addstr("2. Load game\n");
    addstr("Q. Quit\n\n");

    printw("%s\n", message);
    refresh();
}

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

static void draw_portret(const char *sprite[], int rows) {
    for (int i = 0; i < rows; i++) {
        printw("%s\n", sprite[i]);
    }
}

void draw_enemy_portrait(enum EnemyType type) {
    switch (type) {
        case ENEMY_NAPSTABLOOK:
            draw_portret(napstablook, ARRAY_SIZE(napstablook));
            break;
        case ENEMY_TORIEL:
            draw_portret(toriel, ARRAY_SIZE(toriel));
            break;
        case ENEMY_GREATER_DOG:
            draw_portret(greater_dog, ARRAY_SIZE(greater_dog));
            break;
        case ENEMY_PAPYRUS:
            draw_portret(papyrus, ARRAY_SIZE(papyrus));
            break;
        case ENEMY_SHYREN:
            draw_portret(shyren, ARRAY_SIZE(shyren));
            break;
        case ENEMY_UNDYNE:
            draw_portret(undyne, ARRAY_SIZE(undyne));
            break;
        default:
            addstr("     [ ? ]\n");
            break;
    }

    addch('\n');
}
