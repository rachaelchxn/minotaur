// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2026

#include <stdio.h>
#include <stdlib.h>

#include "defines.h"
#include "colours.h"
#include "map.h"

#define BUFFER_SIZE 10


extern char *map;
extern int width, height;

static int is_valid_map_symbol(char c) {
    return c == PLAYER || c == MINOTAUR || c == WALL || c == EMPTY;
}

static int ensure_capacity(char **buffer, int needed_size, int *capacity) {
    if (needed_size <= *capacity) {
        return 1;
    }

    int new_capacity = *capacity;
    if (new_capacity == 0) {
        new_capacity = BUFFER_SIZE;
    }
    while (new_capacity < needed_size) {
        new_capacity *= 2;
    }

    char *new_buffer = realloc(*buffer, (size_t)new_capacity * sizeof(char));
    if (new_buffer == NULL) {
        return 0;
    }

    *buffer = new_buffer;
    *capacity = new_capacity;
    return 1;
}

static int append_map_symbol(char **loaded_map, int *map_size, int *map_capacity, char symbol) {
    if (!ensure_capacity(loaded_map, *map_size + 1, map_capacity)) {
        return 0;
    }

    (*loaded_map)[*map_size] = symbol;
    (*map_size)++;
    return 1;
}

static int process_map_line(const char *line, int line_length, char **loaded_map, int *map_size, int *map_capacity,
                            int *loaded_width) {
    if (line_length == 0) {
        return 0;
    }

    if ((line_length + 2) % 3 != 0) {
        return -1;
    }

    int current_width = (line_length + 2) / 3;

    for (int i = 0; i < line_length; i++) {
        if (i % 3 == 0) {
            if (!is_valid_map_symbol(line[i])) {
                return -1;
            }

            if (!append_map_symbol(loaded_map, map_size, map_capacity, line[i])) {
                return -1;
            }
        } else if (line[i] != ' ' && line[i] != '\t') {
            return -1;
        }
    }

    if (*loaded_width == 0) {
        *loaded_width = current_width;
    } else if (current_width != *loaded_width) {
        return -1;
    }

    return 1;
}

/**
 * You should use this function to print out individual characters
 * in the colours used in the demo.
 * @param c
 */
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
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printc(map[y * width + x]);
            if (x < width - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void print_revealed_map(int player_y, int player_x) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (abs(y - player_y) <= PLAYER_VISION_DISTANCE &&
                abs(x - player_x) <= PLAYER_VISION_DISTANCE) {
                printc(map[y * width + x]);
            } else {
                printc(EMPTY);
            }

            if (x < width - 1) {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int locate_character(char character, int* character_y, int* character_x) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (map[y * width + x] == character) {
                *character_y = y;
                *character_x = x;
                return FOUND_CHARACTER;
            }
        }
    }

    return CHARACTER_NOT_FOUND;
}


char *load_map(char *filename, int *map_height, int *map_width) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    char *loaded_map = NULL;
    int map_capacity = 0;
    int loaded_height = 0;
    int loaded_width = 0;
    int map_size = 0;

    char *line = NULL;
    int line_capacity = 0;
    int line_length = 0;

    int input;
    while ((input = fgetc(file)) != EOF) {
        if (input == '\r') {
            continue;
        }

        if (input != '\n') {
            if (!ensure_capacity(&line, line_length + 1, &line_capacity)) {
                free(line);
                free(loaded_map);
                fclose(file);
                return NULL;
            }
            line[line_length++] = (char) input;
            continue;
        }

        if (line_length > 0) {
            int process_result = process_map_line(line, line_length, &loaded_map, &map_size, &map_capacity, &loaded_width);
            if (process_result < 0) {
                free(line);
                free(loaded_map);
                fclose(file);
                return NULL;
            }
            if (process_result > 0) {
                loaded_height++;
            }
        }

        line_length = 0;
    }

    if (line_length > 0) {
        int process_result = process_map_line(line, line_length, &loaded_map, &map_size, &map_capacity, &loaded_width);
        if (process_result < 0) {
            free(line);
            free(loaded_map);
            fclose(file);
            return NULL;
        }
        if (process_result > 0) {
            loaded_height++;
        }
    }

    free(line);
    fclose(file);

    if (loaded_height == 0 || loaded_width == 0) {
        free(loaded_map);
        return NULL;
    }

    *map_height = loaded_height;
    *map_width = loaded_width;
    return loaded_map;
}
