#ifndef UMBRA_GAME_H
#define UMBRA_GAME_H
#include "player.h"
#include "combat.h"

#define ENCOUNTERS_PER_LOCATION 2


enum BattleResult {
    BATTLE_WON,
    BATTLE_LOST,
    BATTLE_QUIT,
    BATTLE_SPARED,
};
enum LocationType {
    LOCATION_RUINS,
    LOCATION_SNOWDIN,
    LOCATION_WATERFALL
};
struct GameState {
    enum LocationType current_location;
    struct Location location;
    struct Player player;
    struct Encounter encounters[ENCOUNTERS_PER_LOCATION];
};
int run_game(void);


#endif