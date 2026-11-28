#include "dialogue.h"

#include <curses.h>

#include "ui.h"

#include <stdio.h>

static int read_choice(int option_count) {
    while (1) {
        enum Input input = read_input();
        int choice = 0;

        switch (input) {
            case INPUT_CHOICE_1: choice = 1;
                break;
            case INPUT_CHOICE_2: choice = 2;
                break;
            case INPUT_CHOICE_3: choice = 3;
                break;
            case INPUT_QUIT: return 0;
            default: break;
        }

        if (choice >= 1 && choice <= option_count) {
            return choice;
        }
    }
}
static void draw_toriel_dialogue_header(void) {
    clear_screen();
    addstr("=== TORIEL ===\n\n");
    draw_enemy_portrait(ENEMY_TORIEL);
}
enum DialogueResult run_toriel_dialogue(void) {
    clear_screen();

    draw_toriel_dialogue_header();
    addstr("\"Oh, did you want something?\"\n");
    addstr("\n");
    addstr("1. Can we talk?\n");
    addstr("2. What should I do when I meet a monster?\n");
    addstr("3. How can I leave the Ruins?\n");
    addstr("Q. Cancel.\n");
    refresh();

    int choice = read_choice(3);

    if (choice == 0) {
        return DIALOGUE_CANCELLED;
    }

    enum DialogueResult result;

    clear_screen();
    draw_toriel_dialogue_header();

    if (choice == 1) {
        addstr("\"Did you want to hear about the book I am reading?\"\n");
        addstr("\n");
        addstr("1. Yes. What is it about?\n");
        addstr("2. Could you tell me a joke instead?\n");
        addstr("Q. Cancel.\n");
        refresh();


        choice = read_choice(2);

        if (choice == 0) {
            return DIALOGUE_CANCELLED;
        }

        clear_screen();
        draw_toriel_dialogue_header();

        if (choice == 1) {
            addstr("\"It is called '72 Uses for Snails.'\"\n");
            addstr("\"Here is an exciting snail fact.\"\n");
            addstr("\"Did you know that snails...\"\n");
            addstr("\"Have a chainsaw-like tongue called a radula?\"\n");
            addstr("\n");
            addstr("You listen as Toriel shares a fact from her book.\n");

            result = DIALOGUE_SNAIL_FACT;
        } else {
            addstr("\"What did the skeleton tile his roof with?\"\n");
            addstr("\"... SHIN-gles!\"\n");
            addstr("\"Well, I thought it was amusing.\"\n");
            addstr("\n");
            addstr("Your conversation ends with a skeleton joke.\n");

            result = DIALOGUE_JOKE;
        }
    } else if (choice == 2) {
        addstr("\"While you are in a FIGHT,\n");
        addstr("strike up a friendly conversation.\"\n");
        addstr("\"We do not want to hurt anybody, do we...?\"\n");
        addstr("\n");
        addstr("Toriel encourages you to use ACT and SPARE.\n");

        result = DIALOGUE_PEACEFUL_ADVICE;
    } else {
        addstr("\"I know you want to go home, but...\"\n");
        addstr("\"I promise I will take good care of you here.\"\n");
        addstr("\n");
        addstr("1. I will stay for now.\n");
        addstr("2. I still want to leave.\n");
        addstr("Q. Cancel.\n");
        refresh();

        choice = read_choice(2);

        if (choice == 0) {
            return DIALOGUE_CANCELLED;
        }

        clear_screen();
        draw_toriel_dialogue_header();

        if (choice == 1) {
            addstr("\"I am glad to have you living here.\"\n");
            addstr("\"Well, talk to me again if you need anything.\"\n");
            addstr("\n");
            addstr("You agree to remain in the Ruins for now.\n");

            result = DIALOGUE_STAY;
        } else {
            addstr("\"You want to leave so badly?\"\n");
            addstr("\"Prove yourself...\"\n");
            addstr("\"Prove to me you are strong enough to survive!\"\n");
            addstr("\n");
            addstr("Toriel challenges you to prove you are ready.\n");

            result = DIALOGUE_LEAVE;
        }
    }

    addstr("\nPress any key to continue.\n");
    refresh();
    read_input();

    return result;
}
