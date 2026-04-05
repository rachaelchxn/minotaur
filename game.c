// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2026

#include <stdio.h>
#include "defines.h"
#include "game.h"

extern char * map;
extern int height;
extern int width;

int check_win(int player_y, int player_x) {
    // The player wins once they reach or pass through an opening on the boundary.
    if (player_y < 0 || player_y >= height || player_x < 0 || player_x >= width ||
        player_y == 0 || player_y == height - 1 || player_x == 0 || player_x == width - 1) {
        printf("Congratulations! You win!\n");
        return YOU_WIN;
    }
    return KEEP_GOING;
}

int check_loss(int player_y, int player_x, int minotaur_y, int minotaur_x) {
    // Player loses if they share the same tile as the Minotaur
    if (player_y == minotaur_y && player_x == minotaur_x) {
        printf("Sorry, you lose.\n");
        return YOU_LOSE;
    }
    return KEEP_GOING;
}

