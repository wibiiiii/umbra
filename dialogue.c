#include "dialogue.h"
#include "ui.h"

#include <stdio.h>

static int read_choice(int option_count) {
    while (1) {
        enum Input input = read_input();
        int choice = 0;

        switch (input) {
            case INPUT_CHOICE_1: choice = 1; break;
            case INPUT_CHOICE_2: choice = 2; break;
            case INPUT_CHOICE_3: choice = 3; break;
            case INPUT_QUIT: return 0;
            default: break;
        }

        if (choice >= 1 && choice <= option_count) {
            return choice;
        }
    }
}
enum DialogueResult run_toriel_dialogue(void) {
    clear_screen();

    puts("TORIEL");
    puts("\"Oh, did you want something?\"");
    puts("");
    puts("1. Can we talk?");
    puts("2. What should I do when I meet a monster?");
    puts("3. How can I leave the Ruins?");
    puts("Q. Cancel.");
    fflush(stdout);

    int choice = read_choice(3);

    if (choice == 0) {
        return DIALOGUE_CANCELLED;
    }

    enum DialogueResult result;

    clear_screen();
    puts("TORIEL");

    if (choice == 1) {
        puts("\"Did you want to hear about the book I am reading?\"");
        puts("");
        puts("1. Yes. What is it about?");
        puts("2. Could you tell me a joke instead?");
        puts("Q. Cancel.");
        fflush(stdout);

        choice = read_choice(2);

        if (choice == 0) {
            return DIALOGUE_CANCELLED;
        }

        clear_screen();
        puts("TORIEL");

        if (choice == 1) {
            puts("\"It is called '72 Uses for Snails.'\"");
            puts("\"Here is an exciting snail fact.\"");
            puts("\"Did you know that snails...\"");
            puts("\"Have a chainsaw-like tongue called a radula?\"");
            puts("");
            puts("You listen as Toriel shares a fact from her book.");

            result = DIALOGUE_SNAIL_FACT;
        } else {
            puts("\"What did the skeleton tile his roof with?\"");
            puts("\"... SHIN-gles!\"");
            puts("\"Well, I thought it was amusing.\"");
            puts("");
            puts("Your conversation ends with a skeleton joke.");

            result = DIALOGUE_JOKE;
        }
    } else if (choice == 2) {
        puts("\"While you are in a FIGHT,");
        puts("strike up a friendly conversation.\"");
        puts("\"We do not want to hurt anybody, do we...?\"");
        puts("");
        puts("Toriel encourages you to use ACT and SPARE.");

        result = DIALOGUE_PEACEFUL_ADVICE;
    } else {
        puts("\"I know you want to go home, but...\"");
        puts("\"I promise I will take good care of you here.\"");
        puts("");
        puts("1. I will stay for now.");
        puts("2. I still want to leave.");
        puts("Q. Cancel.");
        fflush(stdout);

        choice = read_choice(2);

        if (choice == 0) {
            return DIALOGUE_CANCELLED;
        }

        clear_screen();
        puts("TORIEL");

        if (choice == 1) {
            puts("\"I am glad to have you living here.\"");
            puts("\"Well, talk to me again if you need anything.\"");
            puts("");
            puts("You agree to remain in the Ruins for now.");

            result = DIALOGUE_STAY;
        } else {
            puts("\"You want to leave so badly?\"");
            puts("\"Prove yourself...\"");
            puts("\"Prove to me you are strong enough to survive!\"");
            puts("");
            puts("Toriel challenges you to prove you are ready.");

            result = DIALOGUE_LEAVE;
        }
    }

    puts("\nPress any key to continue.");
    fflush(stdout);
    read_input();

    return result;
}
