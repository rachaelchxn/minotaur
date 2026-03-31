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
    // Print only the tiles within PLAYER_VISION_DISTANCE of the player.
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (abs(y - player_y) <= PLAYER_VISION_DISTANCE &&
                abs(x - player_x) <= PLAYER_VISION_DISTANCE) {
                printc(map[y * width + x]);
                } else {
                    printc(UNKNOWN);
                }

            // Print a space after each tile except the last one in the row.
            if (x < width - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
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
    int stride = 1;

    // Return NULL if the file could not be opened.
    if (fp == NULL) {
        return NULL;
    }

    // First pass: determine the map dimensions.
    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        int line_length = 0;
        int looks_stride_2 = 1;
        int looks_stride_3 = 1;

        // Count characters in the line, ignoring newline characters.
        while (buffer[line_length] != '\0' &&
               buffer[line_length] != '\n' &&
               buffer[line_length] != '\r') {
            line_length++;
        }

        // Skip empty lines.
        if (line_length == 0) {
            continue;
        }

        // Check if the row matches the format: tile, space, tile, space, ...
        for (int i = 1; i < line_length; i++) {
            if (i % 2 == 1 && buffer[i] != ' ') {
                looks_stride_2 = 0;
            }
        }

        // Check if the row matches the format: tile, space, space, tile, ...
        for (int i = 1; i < line_length; i++) {
            if (i % 3 != 0 && buffer[i] != ' ') {
                looks_stride_3 = 0;
            }
        }

        // Use the first non-empty row to determine the file format.
        if (file_width == 0) {
            if (looks_stride_3 && (line_length + 2) % 3 == 0) {
                stride = 3;
                file_width = (line_length + 2) / 3;
            } else if (looks_stride_2 && (line_length + 1) % 2 == 0) {
                stride = 2;
                file_width = (line_length + 1) / 2;
            } else {
                stride = 1;
                file_width = line_length;
            }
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

    // Second pass: copy the map into the allocated array.
    for (int y = 0; y < file_height; ) {
        int line_length = 0;

        if (fgets(buffer, BUFFER_SIZE, fp) == NULL) {
            free(loaded_map);
            fclose(fp);
            return NULL;
        }

        // Count characters in the line, ignoring newline characters.
        while (buffer[line_length] != '\0' &&
               buffer[line_length] != '\n' &&
               buffer[line_length] != '\r') {
            line_length++;
        }

        // Skip empty lines.
        if (line_length == 0) {
            continue;
        }

        // Copy one tile every stride characters.
        for (int x = 0; x < file_width; x++) {
            loaded_map[y * file_width + x] = buffer[x * stride];
        }

        y++;
    }

    fclose(fp);

    // Return the dimensions through the pointer parameters.
    *map_height = file_height;
    *map_width = file_width;

    return loaded_map;
}