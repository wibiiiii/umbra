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
static bool is_valid_save(const struct GameState *game) {
    const struct Location *location = &game->location;
    const struct Player *player = &game->player;

    if (game->current_location != LOCATION_RUINS &&
        game->current_location != LOCATION_SNOWDIN &&
        game->current_location != LOCATION_WATERFALL) {
        return false;
    }

    if (location->rooms_count < ENCOUNTERS_PER_LOCATION ||
        location->rooms_count > MAX_ROOMS) {
        return false;
    }

    if (player->position.row < 0 ||
        player->position.row >= LOCATION_HEIGHT ||
        player->position.col < 0 ||
        player->position.col >= LOCATION_WIDTH) {
        return false;
    }

    char tile = location->tiles[player->position.row]
                               [player->position.col];

    if (tile != ' ' && tile != 'D' && tile != 'I' && tile != 'O') {
        return false;
    }

    if (player->max_hp <= 0 ||
        player->hp <= 0 || player->hp > player->max_hp ||
        player->attack < 0 || player->defense < 0 ||
        player->level < 1 || player->level > 5 ||
        player->xp < 0) {
        return false;
    }

    for (int i = 0; i < location->rooms_count; i++) {
        const struct Room *room = &location->rooms[i];

        if (room->row < 0 || room->row >= LOCATION_HEIGHT ||
            room->col < 0 || room->col >= LOCATION_WIDTH) {
            return false;
        }

        if (room->height < 3 || room->width < 3 ||
            room->height > LOCATION_HEIGHT - room->row ||
            room->width > LOCATION_WIDTH - room->col) {
            return false;
        }

        int interior_height =
            sizeof(room->interior) / sizeof(room->interior[0]);
        int interior_width =
            sizeof(room->interior[0]) / sizeof(room->interior[0][0]);

        if (room->height > interior_height ||
            room->width > interior_width) {
            return false;
        }
    }

    for (int i = 0; i < ENCOUNTERS_PER_LOCATION; i++) {
        const struct Encounter *encounter = &game->encounters[i];

        if (encounter->room_index < 0 ||
            encounter->room_index >= location->rooms_count) {
            return false;
        }

        if (encounter->status != ENCOUNTER_UNRESOLVED &&
            encounter->status != ENCOUNTER_DEFEATED &&
            encounter->status != ENCOUNTER_SPARED) {
            return false;
        }
    }

    return true;
}

bool load_game(struct GameState *game, const char *filename) {
    if (game == NULL || filename == NULL) {
        return false;
    }

    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        return false;
    }

    const char expected_signature[] = "UMBRA_SAVE_1";
    char signature[sizeof(expected_signature)];

    struct GameState loaded = {0};

    bool success =
        fread(signature, sizeof(signature), 1, file) == 1;

    if (success) {
        success = memcmp(
            signature,
            expected_signature,
            sizeof(signature)
        ) == 0;
    }

    if (success) {
        success = fread(&loaded, sizeof(loaded), 1, file) == 1;
    }

    if (fclose(file) != 0) {
        success = false;
    }

    if (!success) {
        return false;
    }

    if (!is_valid_save(&loaded)) {
        return false;
    }

    *game = loaded;
    return true;
}