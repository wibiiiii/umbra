#include "map.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "ui.h"


///check if position is inside location
static bool is_inside_location(int row, int col) {
    return col >= 0 && col < LOCATION_WIDTH
           && row >= 0 && row < LOCATION_HEIGHT;
};

///check if position is walkable:
/// ' ' is floor, 'D' - door, 'I' - entrance into location, 'E' - exit out of location
static bool is_location_walkable(const struct Location *l, int row, int col) {
    if (!is_inside_location(row, col)) {
        return false;
    }
    char tile = l->tiles[row][col];
    return tile == ' ' || tile == 'D' || tile == 'I' || tile == 'O';
}

///fill location with wall - '#'
///initialize room count for location
void fill_location_with_wall(struct Location *l) {
    l->rooms_count = 0;
    for (int row = 0; row < LOCATION_HEIGHT; row++) {
        for (int col = 0; col < LOCATION_WIDTH; col++) {
            l->tiles[row][col] = '#';
        }
    }
}

/// carves room into location, refuses rooms which are too small
///  return true if carving was succeeded
bool carve_room(const struct Room *room, struct Location *location) {
    if (room->height < 3 || room->width < 3) { return false; }

    if (!is_inside_location(room->row, room->col)) {
        return false;
    }

    if (room->height > LOCATION_HEIGHT - room->row ||
        room->width > LOCATION_WIDTH - room->col) {
        return false;
    }

    for (int row = room->row + 1; row < room->row + room->height-1; row++) {
        for (int col = room->col + 1; col < room->col + room->width-1; col++) {
            // made room round not sure if i like that
            // if ((row == room->row + 1 || row == room->row + room->height -1)
            //     && (col == room->col + 1 || col == room->col + room->width-1)) {
            //     location->tiles[row][col] = '*';
            //     } else {
            //         location->tiles[row][col] = ' ';
            //     }
            location->tiles[row][col] = ' ';
        }
    }
    return true;
}

///check for room overlap
static bool rooms_overlap(const struct Room *room1, const struct Room *room2) {
    return room1->row < room2->row + room2->height
           && room1->row + room1->height > room2->row
           && room1->col < room2->col + room2->width
           && room1->col + room1->width > room2->col;
}

bool try_place_room(struct Room *room, struct Location *location) {
    if (location->rooms_count >= MAX_ROOMS) { return false; }

    for (int i = 0; i < location->rooms_count; i++) {
        if (rooms_overlap(room, &location->rooms[i])) {
            return false;
        }
    }

    if (!carve_room(room, location)) {
        return false;
    }

    location->rooms[location->rooms_count] = *room;
    location->rooms_count++;
    return true;
}


/// generate room for location, tries to achieve targeted room count in 100 attempts
/// overlapping rooms or rooms that do not fit into location will not be placed,
/// return true if target count was reached
bool generate_rooms(struct Location *location, int target_room_count) {
    srand((unsigned int) time(NULL));
    if (target_room_count > MAX_ROOMS || target_room_count < 0) {
        return false;
    }

    const int MAX_ATTEMPTS = 100;
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS && location->rooms_count < MAX_ROOMS && location->rooms_count < target_room_count) {
        attempts++;
        struct Room room = {0};

        room.height = 5 + rand() % 5;
        room.height % 2 == 0 ? room.height ++ : room.height;
        room.width = 5 + rand() % 10;
        room.width % 2 == 0 ? room.width++ : room.width;

        //do not think that would ever happen
        if (room.height > LOCATION_HEIGHT - 2 ||
            room.width > LOCATION_WIDTH - 2) {
            continue;
        }

        // I want location border to always be at least 1
        room.row = 1 + rand() % (LOCATION_HEIGHT - room.height - 1);
        room.col = 1 + rand() % (LOCATION_WIDTH - room.width - 1);

        try_place_room(&room, location);
    }
    return location->rooms_count == target_room_count;
}

///connect rooms  by L-shaped corridors
///between centres of two neighbouring rooms
void connect_rooms(struct Location *location) {
    if (location == NULL || location->rooms_count < 2) { return; }

    for (int i = 1; i < location->rooms_count; i++) {
        const struct Room *prev = &location->rooms[i - 1];
        const struct Room *cur = &location->rooms[i];

        //center of the previous room
        int row = prev->row + prev->height / 2;
        int col = prev->col + prev->width / 2;

        //center of the current room
        int c_row = cur->row + cur->height / 2;
        int c_col = cur->col + cur->width / 2;


        while (col != c_col) {
            location->tiles[row][col] = ' ';

            if (col < c_col) {
                col++;
            } else {
                col--;
            }
        }

        while (row != c_row) {
            location->tiles[row][col] = ' ';

            if (row < c_row) {
                row++;
            } else {
                row--;
            }
        }

        location->tiles[row][col] = ' ';
    }
}

///place location entrances depending on closest rooms
bool place_location_entrances(struct Location *location) {
    if (location == NULL || location->rooms_count == 0) { return false; }

    int top_room = 0;
    int bottom_room = 0;

    //room closest to the top and room closest to the bottom
    for (int i = 1; i < location->rooms_count; i++) {
        if (location->rooms[i].row < location->rooms[top_room].row) {
            top_room = i;
        }

        int bottom = location->rooms[i].row
            + location->rooms[i].height;

        int lowest_bottom = location->rooms[bottom_room].row
            + location->rooms[bottom_room].height;

        if (bottom > lowest_bottom) {
            bottom_room = i;
        }
    }

    const struct Room *first = &location->rooms[top_room];
    const struct Room *last = &location->rooms[bottom_room];


    int entrance_col = first->col + first->width / 2;
    int exit_col = last->col + last->width / 2;

    int first_centre_row = first->row + first->height / 2;
    int last_centre_row = last->row + last->height / 2;

    for (int row = 0; row <= first_centre_row; row++) {
        location->tiles[row][entrance_col] = ' ';
    }

    for (int row = last_centre_row; row < LOCATION_HEIGHT; row++) {
        location->tiles[row][exit_col] = ' ';
    }

    location->entrance.row = 0;
    location->entrance.col = entrance_col;

    location->exit.row = LOCATION_HEIGHT - 1;
    location->exit.col = exit_col;

    location->tiles[0][entrance_col] = 'I';

    location->tiles[LOCATION_HEIGHT -1 ][exit_col] = 'O';

    return true;
}

///puts everything together
bool generate_location(struct Location *location, int room_count) {
    if (room_count < 1 || room_count > MAX_ROOMS) {
        return false;
    }

    fill_location_with_wall(location);

    if (!generate_rooms(location, room_count)) {
        return false;
    }

    connect_rooms(location);

    if (!place_location_entrances(location)) {return false;}
    for (int i = 0; i < location->rooms_count; i++) {
        if (!generate_room_interior(location, i)) {
            return false;
        }
    }
    return true;
}

///check if player move is possible
bool try_move_player(const struct Location *location, struct Position *player, int dr, int dc) {
    if (player == NULL || location == NULL ) return false;

    bool vertical = (dr == -1 || dr == 1) && dc == 0;
    bool horizontal = (dc == -1 || dc == 1) && dr == 0;

    if (!vertical && !horizontal) {
        return false;
    }

    int next_row = player->row + dr;
    int next_col = player->col + dc;

    if (!is_location_walkable(location, next_row, next_col)) {
        return false;
    }

    player->row = next_row;
    player->col = next_col;

    return true;
}


int find_room_at(const struct Location *location, int row, int col) {
    for (int i = 0; i < location->rooms_count; i++) {
        const struct Room *room = &location->rooms[i];

        bool inside_rows =
            row > room->row
            && row < room->row + room->height - 1;

        bool inside_columns =
            col > room->col
            && col < room->col + room->width - 1;

        if (inside_rows && inside_columns) {
            return i;
        }
    }

    return -1;
}

bool generate_room_interior(struct Location *location, int room_index) {
    if (room_index < 0 || room_index >= location->rooms_count) {
        return false;
    }

    struct Room *room = &location->rooms[room_index];

    for (int row = 0; row < room->height; row++) {
        for (int col = 0; col < room->width; col++) {
            int location_row = room->row + row;
            int location_col = room->col + col;

            char tile = location->tiles[location_row][location_col];

            bool border =
                row == 0 || row == room->height - 1
                || col == 0 || col == room->width - 1;

            if (border && tile == ' ') {
                room->interior[row][col] = 'D';
            } else {
                room->interior[row][col] = tile;
            }
        }
    }

    return true;
}