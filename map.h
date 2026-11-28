#ifndef UMBRA_MAP_H
#define UMBRA_MAP_H

#define LOCATION_HEIGHT 20
#define LOCATION_WIDTH 55
#define MAX_ROOM_HEIGHT 9
#define MAX_ROOM_WIDTH 14
#define MAX_ROOMS 7
#include <stdbool.h>


struct Room {
    int row;
    int col;
    int width;
    int height;
    char interior[MAX_ROOM_HEIGHT][MAX_ROOM_WIDTH];
};
struct Position {
    int row;
    int col;
};

struct Location{
    char tiles[LOCATION_HEIGHT][LOCATION_WIDTH];
    struct Room rooms[MAX_ROOMS];
    int rooms_count;
    struct Position entrance;
    struct Position exit;
};
enum LocationType {
    LOCATION_RUINS,
    LOCATION_SNOWDIN,
    LOCATION_WATERFALL
};


void fill_location_with_wall(struct Location *location);
bool carve_room(const struct Room *room, struct Location *location);
bool try_place_room(struct Room *room, struct Location *location);
bool generate_rooms(struct Location *location, int target_room_count);
bool connect_rooms(struct Location *location);
bool place_location_entrances(struct Location *location);
bool generate_location(struct Location *location, int room_count);
bool try_move_player(const struct Location *location, struct Position *player, int dr, int dc);
int find_room_at(const struct Location *location, int row, int col);
bool generate_room_interior(struct Location *location, int room_index);

#endif
