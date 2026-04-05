// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2026

#include "defines.h"
#include "character.h"

extern char * map;
extern int height;
extern int width;

char sees_player(int player_y, int player_x, int minotaur_y, int minotaur_x) {
    if (player_y == minotaur_y && player_x == minotaur_x) {
        return CAUGHT_PLAYER;
    }

    if (player_y == minotaur_y) {
        int start_x = (player_x < minotaur_x) ? player_x + 1 : minotaur_x + 1;
        int end_x   = (player_x < minotaur_x) ? minotaur_x - 1 : player_x - 1;
        for (int x = start_x; x <= end_x; x++) {
            if (map[player_y * width + x] == WALL) return SEES_NOTHING;
        }
        return (player_x < minotaur_x) ? LEFT : RIGHT;
    }

    if (player_x == minotaur_x) {
        int start_y = (player_y < minotaur_y) ? player_y + 1 : minotaur_y + 1;
        int end_y   = (player_y < minotaur_y) ? minotaur_y - 1 : player_y - 1;
        for (int y = start_y; y <= end_y; y++) {
            if (map[y * width + player_x] == WALL) return SEES_NOTHING;
        }
        return (player_y < minotaur_y) ? UP : DOWN;
    }

    return SEES_NOTHING;
}

int move_character(int * y, int * x, char direction, char character) {
    int new_y = *y;
    int new_x = *x;

    if      (direction == UP)    new_y--;
    else if (direction == DOWN)  new_y++;
    else if (direction == LEFT)  new_x--;
    else if (direction == RIGHT) new_x++;
    else return MOVED_INVALID_DIRECTION;

    if (new_y < 0 || new_y >= height || new_x < 0 || new_x >= width) {
        return MOVED_WALL;
    }

    if (map[new_y * width + new_x] == WALL) {
        return MOVED_WALL;
    }

    map[*y * width + *x] = EMPTY;
    map[new_y * width + new_x] = character;
    *y = new_y;
    *x = new_x;
    return MOVED_OKAY;
}

int charge_minotaur(int *y, int *x, int player_y, int player_x, char charge_direction) {
    if (charge_direction != UP && charge_direction != DOWN &&
        charge_direction != LEFT && charge_direction != RIGHT) {
        return MOVED_INVALID_DIRECTION;
    }

    for (int step = 0; step < MINOTAUR_CHARGE_STEP_SIZE; step++) {
        int new_y = *y;
        int new_x = *x;

        if      (charge_direction == UP)    new_y--;
        else if (charge_direction == DOWN)  new_y++;
        else if (charge_direction == LEFT)  new_x--;
        else                                new_x++;

        if (new_y < 0 || new_y >= height || new_x < 0 || new_x >= width) {
            return MOVED_WALL;
        }

        int destination_index = new_y * width + new_x;
        char destination = map[destination_index];

        map[*y * width + *x] = EMPTY;
        map[destination_index] = MINOTAUR;
        *y = new_y;
        *x = new_x;

        if (*y == player_y && *x == player_x) {
            return CAUGHT_PLAYER;
        }

        if (destination == WALL) {
            return MOVED_WALL;
        }
    }
    return MOVED_OKAY;
}
