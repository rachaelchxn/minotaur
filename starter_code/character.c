// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2026

#include "defines.h"
#include "character.h"

extern char * map;
extern int height;
extern int width;

char sees_player(int player_y, int player_x, int minotaur_y, int minotaur_x) {

    // check to see if the Minotaur has caught the player
    if (player_y == minotaur_y && player_x == minotaur_x) {
        return SEES_NOTHING;
    }

    // check if neither the x nor y coordinate is the same as the player
    if (player_y != minotaur_y && player_x != minotaur_x) {
        return SEES_NOTHING;
    }

    // if one of them is the same, check if the path in between is clear

    // same row
    if (player_y == minotaur_y) {

        // player is to the right
        if (player_x > minotaur_x) {
            for (int x = minotaur_x + 1; x < player_x; x++) {
                // if there's a wall in between, they can't see
                if (map[player_y * width + x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return RIGHT;
        }

        // player is to the left
        if (player_x < minotaur_x) {
            for (int x = player_x + 1; x < minotaur_x; x++) {
                if (map[player_y * width + x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return LEFT;
        }
    }

    // same column
    if (player_x == minotaur_x) {

        // player is below
        if (player_y > minotaur_y) {
            for (int y = minotaur_y + 1; y < player_y; y++) {
                if (map[y * width + player_x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return DOWN;
        }

        // player is above
        if (player_y < minotaur_y) {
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

    // check for an invalid direction (not LEFT, RIGHT, UP, or DOWN)
    if (direction != UP && direction != DOWN && direction != LEFT && direction != RIGHT) {
        return MOVED_INVALID_DIRECTION;
    }
    // calculate the new coordinates to use on success (store in local variables)
    if (direction == UP) {
        new_y--;
    } else if (direction == DOWN) {
        new_y++;
    } else if (direction == LEFT) {
        new_x--;
    } else if (direction == RIGHT) {
        new_x++;
    }
    // check if the new coordinates point to a wallg
    if (new_y < 0 || new_y >= height || new_x < 0 || new_x >= width) {
        return MOVED_WALL;
    }

    if (map[new_y * width + new_x] == WALL) {
        return MOVED_WALL;
    }

    // at this point, the move is known to be valid (OK direction and not a wall)

    // remove character from the old position and replace with EMPTY
    map[*y * width + *x] = EMPTY;
    // set character in the new position in map
    map[new_y * width + new_x] = character;
    // update the x/y coordinate pointers
    *y = new_y;
    *x = new_x;

    return MOVED_OKAY;
}

int charge_minotaur(int *y, int *x, int player_y, int player_x, char charge_direction) {

    // call move_character twice or until a wall is hit
    for (int i = 0; i < 2; i++) {

        int result = move_character(y, x, charge_direction, MINOTAUR);

        // when the wall is hit
        if (result == MOVED_WALL) {

            // calculate the new coordinates
            int new_y = *y;
            int new_x = *x;

            if (charge_direction == UP) {
                new_y--;
            } else if (charge_direction == DOWN) {
                new_y++;
            } else if (charge_direction == LEFT) {
                new_x--;
            } else if (charge_direction == RIGHT) {
                new_x++;
            }

            // break the wall (if inside bounds)
            if (new_y >= 0 && new_y < height && new_x >= 0 && new_x < width) {
                map[new_y * width + new_x] = EMPTY;
            }

            return MOVED_WALL;
        }

        // optional: stop if catches player
        if (*y == player_y && *x == player_x) {
            return MOVED_OKAY;
        }
    }

    return MOVED_OKAY;
}