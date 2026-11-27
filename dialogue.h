#ifndef UMBRA_DIALOGUE_H
#define UMBRA_DIALOGUE_H

enum DialogueResult {
    DIALOGUE_CANCELLED,
    DIALOGUE_SNAIL_FACT,
    DIALOGUE_JOKE,
    DIALOGUE_PEACEFUL_ADVICE,
    DIALOGUE_STAY,
    DIALOGUE_LEAVE
};

enum DialogueResult run_toriel_dialogue(void);

#endif