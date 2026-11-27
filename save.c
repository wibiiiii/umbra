#include "save.h"
#include <stdio.h>
#include <string.h>
bool save_game(const struct GameState *game, const char *filename) {
    if (game == NULL || filename == NULL) {
        return false;
    }

    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return false;
    }

    const char signature[] = "UMBRA_SAVE_1";

    bool success =
        fwrite(signature, sizeof(signature), 1, file) == 1;
    if (success) {
        success = fwrite(game, sizeof(*game), 1, file) == 1;
    }

    if (fclose(file) != 0) {
        success = false;
    }

    return success;
}
