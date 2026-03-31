// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

#include <stdio.h>
#include <stdlib.h>

#include "defines.h"
#include "colours.h"
#include "map.h"

#define BUFFER_SIZE 1000

extern char *map;
extern int width, height;

static void printc(char c) {
    switch (c) {
        case WALL:
            change_text_colour(BLUE);
            break;
        case MINOTAUR:
            change_text_colour(MAGENTA);
            break;
        case PLAYER:
            change_text_colour(YELLOW);
            break;
        default:
            change_text_colour(WHITE);
    }
    printf("%c", c);
}

void print_map(void) {
    // Print the full map row by row with spaces between tiles.
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printc(map[y * width + x]);

            // Print a space after each tile except the last one in the row.
            if (x < width - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void print_revealed_map(int player_y, int player_x) {
    // Only the map within PLAYER_VISION_DISTANCE of the player (including diagonals) should be printed
}

int locate_character(char character, int* character_y, int* character_x) {
    // Search the full map for the requested character.
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (map[y * width + x] == character) {
                // Store the coordinates using pass by reference.
                *character_y = y;
                *character_x = x;
                return FOUND_CHARACTER;
            }
        }
    }

    // Return CHARACTER_NOT_FOUND if the character does not appear in the map.
    return CHARACTER_NOT_FOUND;
}

char *load_map(char *filename, int *map_height, int *map_width) {
    FILE *fp = fopen(filename, "r");
    char buffer[BUFFER_SIZE];
    char *loaded_map;
    int file_height = 0;
    int file_width = 0;

    // Return NULL if the file could not be opened.
    if (fp == NULL) {
        return NULL;
    }

    // First pass: determine the map dimensions.
    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        int line_length = 0;

        // Count characters in the row, ignoring newline characters.
        while (buffer[line_length] != '\0' &&
               buffer[line_length] != '\n' &&
               buffer[line_length] != '\r') {
            line_length++;
               }

        // In the saved map format, each tile is followed by a space.
        // For example, a width-7 map row has length 14.
        if (file_width == 0) {
            file_width = (line_length + 1) / 2;
        }

        file_height++;
    }

    // Return NULL if the file was empty.
    if (file_height == 0 || file_width == 0) {
        fclose(fp);
        return NULL;
    }

    // Allocate memory for the map as a 1D character array.
    loaded_map = (char *)malloc(file_height * file_width * sizeof(char));
    if (loaded_map == NULL) {
        fclose(fp);
        return NULL;
    }

    // Return to the start of the file to copy the map contents.
    rewind(fp);

    // Second pass: copy every tile character into the map array.
    for (int y = 0; y < file_height; y++) {
        if (fgets(buffer, BUFFER_SIZE, fp) == NULL) {
            free(loaded_map);
            fclose(fp);
            return NULL;
        }

        for (int x = 0; x < file_width; x++) {
            loaded_map[y * file_width + x] = buffer[2 * x];
        }
    }

    fclose(fp);

    // Return the map dimensions through the pointer parameters.
    *map_height = file_height;
    *map_width = file_width;

    return loaded_map;
}