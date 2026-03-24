// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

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
        if (player_x > minotaur_x) {
            for (int x = minotaur_x + 1; x < player_x; x++) {
                if (map[player_y * width + x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return RIGHT;
        } else {
            for (int x = player_x + 1; x < minotaur_x; x++) {
                if (map[player_y * width + x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return LEFT;
        }
    }

    if (player_x == minotaur_x) {
        if (player_y > minotaur_y) {
            for (int y = minotaur_y + 1; y < player_y; y++) {
                if (map[y * width + player_x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return DOWN;
        } else {
            for (int y = player_y + 1; y < minotaur_y; y++) {
                if (map[y * width + player_x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return UP;
        }
    }

    return SEES_NOTHING;
}

int move_character(int * y, int * x, char direction, char character) {
    int new_y = *y;
    int new_x = *x;

    if (direction == UP) {
        new_y--;
    } else if (direction == DOWN) {
        new_y++;
    } else if (direction == LEFT) {
        new_x--;
    } else if (direction == RIGHT) {
        new_x++;
    } else {
        return MOVED_INVALID_DIRECTION;
    }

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
    int result;

    result = move_character(y, x, charge_direction, MINOTAUR);
    if (result == MOVED_INVALID_DIRECTION) {
        return MOVED_INVALID_DIRECTION;
    }

    if (*y == player_y && *x == player_x) {
        return CAUGHT_PLAYER;
    }

    if (result == MOVED_WALL) {
        int wall_y = *y;
        int wall_x = *x;

        if (charge_direction == UP) {
            wall_y--;
        } else if (charge_direction == DOWN) {
            wall_y++;
        } else if (charge_direction == LEFT) {
            wall_x--;
        } else if (charge_direction == RIGHT) {
            wall_x++;
        }

        if (wall_y >= 0 && wall_y < height && wall_x >= 0 && wall_x < width) {
            map[*y * width + *x] = EMPTY;
            map[wall_y * width + wall_x] = MINOTAUR;
            *y = wall_y;
            *x = wall_x;
        }

        return MOVED_WALL;
    }

    result = move_character(y, x, charge_direction, MINOTAUR);
    if (result == MOVED_INVALID_DIRECTION) {
        return MOVED_INVALID_DIRECTION;
    }

    if (*y == player_y && *x == player_x) {
        return CAUGHT_PLAYER;
    }

    if (result == MOVED_WALL) {
        int wall_y = *y;
        int wall_x = *x;

        if (charge_direction == UP) {
            wall_y--;
        } else if (charge_direction == DOWN) {
            wall_y++;
        } else if (charge_direction == LEFT) {
            wall_x--;
        } else if (charge_direction == RIGHT) {
            wall_x++;
        }

        if (wall_y >= 0 && wall_y < height && wall_x >= 0 && wall_x < width) {
            map[*y * width + *x] = EMPTY;
            map[wall_y * width + wall_x] = MINOTAUR;
            *y = wall_y;
            *x = wall_x;
        }

        return MOVED_WALL;
    }

    return MOVED_OKAY;
}
