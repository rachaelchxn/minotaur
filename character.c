// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

#include "defines.h"
#include "character.h"

extern char * map;
extern int height;
extern int width;

char sees_player(int player_y, int player_x, int minotaur_y, int minotaur_x) {
    // Return CAUGHT_PLAYER if the Minotaur is already on the player's tile.
    if (player_y == minotaur_y && player_x == minotaur_x) {
        return CAUGHT_PLAYER;
    }

    // If the player is not in the same row or column, there is no direct line of sight.
    if (player_y != minotaur_y && player_x != minotaur_x) {
        return SEES_NOTHING;
    }

    // Check horizontal line of sight when the player and Minotaur are in the same row.
    if (player_y == minotaur_y) {
        if (player_x > minotaur_x) {
            // Check every tile between the Minotaur and player for a wall.
            for (int x = minotaur_x + 1; x < player_x; x++) {
                if (map[player_y * width + x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return RIGHT;
        } else {
            // Check every tile between the player and Minotaur for a wall.
            for (int x = player_x + 1; x < minotaur_x; x++) {
                if (map[player_y * width + x] == WALL) {
                    return SEES_NOTHING;
                }
            }
            return LEFT;
        }
    }

    // Check vertical line of sight when the player and Minotaur are in the same column.
    if (player_y > minotaur_y) {
        // Check every tile between the Minotaur and player for a wall.
        for (int y = minotaur_y + 1; y < player_y; y++) {
            if (map[y * width + player_x] == WALL) {
                return SEES_NOTHING;
            }
        }
        return DOWN;
    } else {
        // Check every tile between the player and Minotaur for a wall.
        for (int y = player_y + 1; y < minotaur_y; y++) {
            if (map[y * width + player_x] == WALL) {
                return SEES_NOTHING;
            }
        }
        return UP;
    }
}

int move_character(int * y, int * x, char direction, char character) {
    // Start from the current position and update temporary coordinates first.
    int new_y = *y;
    int new_x = *x;

    // Return MOVED_INVALID_DIRECTION if the input is not a valid direction.
    if (direction != UP && direction != DOWN && direction != LEFT && direction != RIGHT) {
        return MOVED_INVALID_DIRECTION;
    }

    // Update the temporary coordinates based on the requested direction.
    if (direction == UP) {
        new_y--;
    } else if (direction == DOWN) {
        new_y++;
    } else if (direction == LEFT) {
        new_x--;
    } else if (direction == RIGHT) {
        new_x++;
    }

    // Return MOVED_WALL if the new position is outside the map.
    if (new_y < 0 || new_y >= height || new_x < 0 || new_x >= width) {
        return MOVED_WALL;
    }

    // Return MOVED_WALL if the new position is a wall tile.
    if (map[new_y * width + new_x] == WALL) {
        return MOVED_WALL;
    }

    // Clear the old position.
    map[*y * width + *x] = EMPTY;

    // Place the character in the new position.
    map[new_y * width + new_x] = character;

    // Update the coordinates through the pointers.
    *y = new_y;
    *x = new_x;

    return MOVED_OKAY;
}

int charge_minotaur(int *y, int *x, int player_y, int player_x, char charge_direction) {
    // The Minotaur can move up to MINOTAUR_CHARGE_STEP_SIZE times during a charge.
    for (int step = 0; step < MINOTAUR_CHARGE_STEP_SIZE; step++) {
        // Move one step using the same movement logic as move_character().
        int result = move_character(y, x, charge_direction, MINOTAUR);

        // Stop immediately if the direction is invalid.
        if (result == MOVED_INVALID_DIRECTION) {
            return MOVED_INVALID_DIRECTION;
        }

        // Check if the Minotaur catches the player after this step.
        if (*y == player_y && *x == player_x) {
            return CAUGHT_PLAYER;
        }

        // If a wall is hit, move the Minotaur into the wall tile and stop the charge.
        if (result == MOVED_WALL) {
            int new_y = *y;
            int new_x = *x;

            // Compute the wall position based on the charge direction.
            if (charge_direction == UP) {
                new_y--;
            } else if (charge_direction == DOWN) {
                new_y++;
            } else if (charge_direction == LEFT) {
                new_x--;
            } else if (charge_direction == RIGHT) {
                new_x++;
            }

            // Only update the map if the wall tile is still inside the map bounds.
            if (new_y >= 0 && new_y < height && new_x >= 0 && new_x < width) {
                map[*y * width + *x] = EMPTY;
                map[new_y * width + new_x] = MINOTAUR;
                *y = new_y;
                *x = new_x;
            }

            return MOVED_WALL;
        }
    }

    // Return MOVED_OKAY if the full charge completes without hitting a wall or player.
    return MOVED_OKAY;
}
