#ifndef UMBRA_MAP_H
#define UMBRA_MAP_H

#define LOCATION_HEIGHT 20
#define LOCATION_WIDTH 55
#define MAX_ROOMS 7
#include <stdbool.h>


struct Room {
    int row;
    int col;
    int width;
    int height;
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


void fill_location_with_wall(struct Location *location);
bool carve_room(const struct Room *room, struct Location *location);
bool try_place_room(struct Room *room, struct Location *location);
bool generate_rooms(struct Location *location, int target_room_count);
void connect_rooms(struct Location *location);
bool place_location_entrances(struct Location *location);
bool generate_location(struct Location *location, int room_count);

#endif
