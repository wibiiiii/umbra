#ifndef UMBRA_GAME_H
#define UMBRA_GAME_H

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
int run_game(void);


#endif