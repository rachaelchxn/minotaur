
// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2026

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <stdio.h>
#include <stdlib.h>
#include <string>

// make sure not to modify anything in this extern block
extern "C"{
#include "defines.h"
#include "map.h"
#include "character.h"
#include "game.h"
extern char *map;
extern int width, height;
}

/**
 * This file is where you should put your tests for your code.
 * Your code must have tests that execute at least 85% of the code in
 * required functions for you to get full marks for the project.
 * Make sure to check out the course videos on automated testing for
 * more information about how to write tests.
 */

static void write_map_file(const char *filename, const char *contents) {
    FILE *file = fopen(filename, "w");
    REQUIRE(file != NULL);
    fputs(contents, file);
    fclose(file);
}

static const char *scripted_input = NULL;
static int scripted_input_index = 0;
static std::string freed_map_snapshot;

extern "C" char test_scripted_getch(void) {
    if (scripted_input == NULL) {
        return 4;
    }

    char next_input = scripted_input[scripted_input_index];
    if (next_input == '\0') {
        return 4;
    }

    scripted_input_index++;
    return next_input;
}

static void set_scripted_input(const char *inputs) {
    scripted_input = inputs;
    scripted_input_index = 0;
}

extern "C" void test_free(void *ptr) {
    if (ptr == map && ptr != NULL) {
        freed_map_snapshot.assign(map, map + width * height);
    }
    free(ptr);
}

#undef MAP_NAME
#define MAP_NAME ((char *) "temp_week4_main_map.txt")
#define main project_main_for_tests
#define getch test_scripted_getch
#define free test_free
extern "C" {
#include "apsc142project.c"
}
#undef free
#undef getch
#undef main
#undef MAP_NAME

/* Tests for map.c */
TEST_SUITE_BEGIN("Map tests");

// Tests for load_map
TEST_CASE("load_map loads a valid rectangular map file") {
    const char *filename = "temp_week3_map_success.txt";
    write_map_file(filename,
                   "W  W  W\n"
                   "P     M\n"
                   "W  W  W\n");

    int loaded_height = 99;
    int loaded_width = 99;
    char *loaded_map = load_map((char *) filename, &loaded_height, &loaded_width);

    REQUIRE(loaded_map != NULL);
    CHECK(loaded_height == 3);
    CHECK(loaded_width == 3);
    CHECK(loaded_map[0] == WALL);
    CHECK(loaded_map[1] == WALL);
    CHECK(loaded_map[2] == WALL);
    CHECK(loaded_map[3] == PLAYER);
    CHECK(loaded_map[4] == EMPTY);
    CHECK(loaded_map[5] == MINOTAUR);
    CHECK(loaded_map[6] == WALL);
    CHECK(loaded_map[7] == WALL);
    CHECK(loaded_map[8] == WALL);

    free(loaded_map);
    remove(filename);
}

TEST_CASE("load_map returns NULL when file does not exist") {
    int loaded_height = 7;
    int loaded_width = 8;

    char *loaded_map = load_map((char *) "definitely_missing_week3_map.txt", &loaded_height, &loaded_width);

    CHECK(loaded_map == NULL);
    CHECK(loaded_height == 7);
    CHECK(loaded_width == 8);
}

TEST_CASE("load_map loads a valid map file without a trailing newline") {
    const char *filename = "temp_week4_map_no_newline.txt";
    write_map_file(filename,
                   "W  W  W\n"
                   "W  P  W\n"
                   "W  M  W");

    int loaded_height = 0;
    int loaded_width = 0;
    char *loaded_map = load_map((char *) filename, &loaded_height, &loaded_width);

    REQUIRE(loaded_map != NULL);
    CHECK(loaded_height == 3);
    CHECK(loaded_width == 3);
    CHECK(loaded_map[4] == PLAYER);
    CHECK(loaded_map[7] == MINOTAUR);

    free(loaded_map);
    remove(filename);
}

TEST_CASE("load_map returns NULL for a map with inconsistent row widths") {
    const char *filename = "temp_week4_bad_width_map.txt";
    write_map_file(filename,
                   "W  W  W\n"
                   "W  P\n"
                   "W  M  W\n");

    int loaded_height = 13;
    int loaded_width = 14;
    char *loaded_map = load_map((char *) filename, &loaded_height, &loaded_width);

    CHECK(loaded_map == NULL);
    CHECK(loaded_height == 13);
    CHECK(loaded_width == 14);

    remove(filename);
}

TEST_CASE("load_map returns NULL for a map with invalid symbols") {
    const char *filename = "temp_week4_bad_symbol_map.txt";
    write_map_file(filename,
                   "W  W  W\n"
                   "W  X  W\n"
                   "W  M  W");

    int loaded_height = 21;
    int loaded_width = 22;
    char *loaded_map = load_map((char *) filename, &loaded_height, &loaded_width);

    CHECK(loaded_map == NULL);
    CHECK(loaded_height == 21);
    CHECK(loaded_width == 22);

    remove(filename);
}

TEST_CASE("load_map returns NULL for an empty file") {
    const char *filename = "temp_week4_empty_map.txt";
    write_map_file(filename, "");

    int loaded_height = 31;
    int loaded_width = 32;
    char *loaded_map = load_map((char *) filename, &loaded_height, &loaded_width);

    CHECK(loaded_map == NULL);
    CHECK(loaded_height == 31);
    CHECK(loaded_width == 32);

    remove(filename);
}

TEST_CASE("locate_character finds player and minotaur positions") {
    char test_map[] = {
        WALL, EMPTY, EMPTY,
        PLAYER, EMPTY, MINOTAUR
    };
    map = test_map;
    width = 3;
    height = 2;

    int y = -1;
    int x = -1;
    CHECK(locate_character(PLAYER, &y, &x) == FOUND_CHARACTER);
    CHECK(y == 1);
    CHECK(x == 0);

    y = -1;
    x = -1;
    CHECK(locate_character(MINOTAUR, &y, &x) == FOUND_CHARACTER);
    CHECK(y == 1);
    CHECK(x == 2);
}

TEST_CASE("locate_character returns CHARACTER_NOT_FOUND when missing") {
    char test_map[] = {
        WALL, EMPTY,
        EMPTY, PLAYER
    };
    map = test_map;
    width = 2;
    height = 2;

    int y = 11;
    int x = 12;
    CHECK(locate_character(MINOTAUR, &y, &x) == CHARACTER_NOT_FOUND);
    CHECK(y == 11);
    CHECK(x == 12);
}

TEST_CASE("print_revealed_map does not crash or mutate the underlying map") {
    char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, EMPTY, EMPTY, EMPTY, WALL,
        WALL, EMPTY, PLAYER, EMPTY, WALL,
        WALL, EMPTY, EMPTY, MINOTAUR, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    char original_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, EMPTY, EMPTY, EMPTY, WALL,
        WALL, EMPTY, PLAYER, EMPTY, WALL,
        WALL, EMPTY, EMPTY, MINOTAUR, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    map = test_map;
    width = 5;
    height = 5;

    print_revealed_map(2, 2);

    for (int i = 0; i < width * height; i++) {
        CHECK(test_map[i] == original_map[i]);
    }
}

// Smoke test for print_map: set up a minimal 3x3 map and verify it does not crash
TEST_CASE("print_map does not crash with a valid map") {
    char test_map[] = {
        WALL,  WALL,  WALL,
        WALL,  PLAYER, WALL,
        WALL,  WALL,  WALL
    };
    map = test_map;
    width = 3;
    height = 3;
    // If print_map completes without crashing, the test passes
    print_map();
    CHECK(true);
}

TEST_SUITE_END();

/* tests for character.c */
TEST_SUITE_BEGIN("Character tests");

// tests for move_character
TEST_CASE("move_character returns MOVED_INVALID_DIRECTION for unknown direction") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY,
        EMPTY, PLAYER, EMPTY,
        EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 3; height = 3;
    int py = 1, px = 1;
    CHECK(move_character(&py, &px, 'z', PLAYER) == MOVED_INVALID_DIRECTION);
    CHECK(py == 1); CHECK(px == 1);
}

TEST_CASE("move_character returns MOVED_WALL when blocked by a wall") {
    char test_map[] = {
        WALL, WALL, WALL,
        WALL, PLAYER, WALL,
        WALL, WALL, WALL
    };
    map = test_map; width = 3; height = 3;
    int py = 1, px = 1;
    CHECK(move_character(&py, &px, UP, PLAYER) == MOVED_WALL);
    CHECK(py == 1); CHECK(px == 1);
    CHECK(test_map[1 * 3 + 1] == PLAYER);
}

TEST_CASE("move_character moves player UP and updates map and coordinates") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY,
        EMPTY, PLAYER, EMPTY,
        EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 3; height = 3;
    int py = 1, px = 1;
    CHECK(move_character(&py, &px, UP, PLAYER) == MOVED_OKAY);
    CHECK(py == 0); CHECK(px == 1);
    CHECK(test_map[0 * 3 + 1] == PLAYER);
    CHECK(test_map[1 * 3 + 1] == EMPTY);
}

TEST_CASE("move_character moves player DOWN") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY,
        EMPTY, PLAYER, EMPTY,
        EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 3; height = 3;
    int py = 1, px = 1;
    CHECK(move_character(&py, &px, DOWN, PLAYER) == MOVED_OKAY);
    CHECK(py == 2); CHECK(px == 1);
}

TEST_CASE("move_character moves player LEFT") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY,
        EMPTY, PLAYER, EMPTY,
        EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 3; height = 3;
    int py = 1, px = 1;
    CHECK(move_character(&py, &px, LEFT, PLAYER) == MOVED_OKAY);
    CHECK(py == 1); CHECK(px == 0);
}

TEST_CASE("move_character moves player RIGHT") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY,
        EMPTY, PLAYER, EMPTY,
        EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 3; height = 3;
    int py = 1, px = 1;
    CHECK(move_character(&py, &px, RIGHT, PLAYER) == MOVED_OKAY);
    CHECK(py == 1); CHECK(px == 2);
}

TEST_CASE("move_character does not allow the player to move outside of the map") {
    char test_map[] = {
        PLAYER, EMPTY,
        WALL, WALL
    };
    map = test_map; width = 2; height = 2;
    int py = 0, px = 0;

    CHECK(move_character(&py, &px, LEFT, PLAYER) == MOVED_WALL);
    CHECK(py == 0);
    CHECK(px == 0);
    CHECK(test_map[0] == PLAYER);
}

TEST_CASE("move_character does not allow minotaur to leave the map") {
    char test_map[] = {
        MINOTAUR, EMPTY,
        EMPTY, EMPTY
    };
    map = test_map; width = 2; height = 2;
    int my = 0, mx = 0;

    CHECK(move_character(&my, &mx, LEFT, MINOTAUR) == MOVED_WALL);
    CHECK(my == 0);
    CHECK(mx == 0);
    CHECK(test_map[0] == MINOTAUR);
}

// tests for sees_player
TEST_CASE("sees_player returns CAUGHT_PLAYER when on the same tile") {
    char test_map[] = { EMPTY, EMPTY, EMPTY };
    map = test_map; width = 3; height = 1;
    CHECK(sees_player(0, 1, 0, 1) == CAUGHT_PLAYER);
}

TEST_CASE("sees_player returns LEFT when player is left of Minotaur with no walls") {
    char test_map[] = {
        PLAYER, EMPTY, EMPTY, EMPTY, MINOTAUR
    };
    map = test_map; width = 5; height = 1;
    CHECK(sees_player(0, 0, 0, 4) == LEFT);
}

TEST_CASE("sees_player returns RIGHT when player is right of Minotaur with no walls") {
    char test_map[] = {
        MINOTAUR, EMPTY, EMPTY, EMPTY, PLAYER
    };
    map = test_map; width = 5; height = 1;
    CHECK(sees_player(0, 4, 0, 0) == RIGHT);
}

TEST_CASE("sees_player returns UP when player is above Minotaur with no walls") {
    char test_map[] = {
        PLAYER,
        EMPTY,
        MINOTAUR
    };
    map = test_map; width = 1; height = 3;
    CHECK(sees_player(0, 0, 2, 0) == UP);
}

TEST_CASE("sees_player returns DOWN when player is below Minotaur with no walls") {
    char test_map[] = {
        MINOTAUR,
        EMPTY,
        PLAYER
    };
    map = test_map; width = 1; height = 3;
    CHECK(sees_player(2, 0, 0, 0) == DOWN);
}

TEST_CASE("sees_player returns SEES_NOTHING when wall blocks line of sight") {
    char test_map[] = {
        PLAYER, EMPTY, WALL, EMPTY, MINOTAUR
    };
    map = test_map; width = 5; height = 1;
    CHECK(sees_player(0, 0, 0, 4) == SEES_NOTHING);
}

TEST_CASE("sees_player returns SEES_NOTHING when not in same row or column") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY,
        EMPTY, PLAYER, EMPTY,
        EMPTY, EMPTY, MINOTAUR
    };
    map = test_map; width = 3; height = 3;
    CHECK(sees_player(1, 1, 2, 2) == SEES_NOTHING);
}

// tests for charge_minotaur
TEST_CASE("charge_minotaur returns MOVED_INVALID_DIRECTION for bad direction") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY,
        EMPTY, MINOTAUR, EMPTY,
        EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 3; height = 3;
    int my = 1, mx = 1;
    CHECK(charge_minotaur(&my, &mx, 0, 0, 'z') == MOVED_INVALID_DIRECTION);
}

TEST_CASE("charge_minotaur moves Minotaur 2 tiles when path is clear") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, EMPTY, MINOTAUR, EMPTY, EMPTY,
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 5; height = 3;
    int my = 1, mx = 2;
    CHECK(charge_minotaur(&my, &mx, 0, 0, RIGHT) == MOVED_OKAY);
    CHECK(my == 1); CHECK(mx == 4);
    CHECK(test_map[1 * 5 + 4] == MINOTAUR);
    CHECK(test_map[1 * 5 + 2] == EMPTY);
}

TEST_CASE("charge_minotaur destroys wall and returns MOVED_WALL") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, EMPTY, MINOTAUR, WALL,
        EMPTY, EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 4; height = 3;
    int my = 1, mx = 2;
    CHECK(charge_minotaur(&my, &mx, 0, 0, RIGHT) == MOVED_WALL);
    CHECK(my == 1); CHECK(mx == 3);
    CHECK(test_map[1 * 4 + 3] == MINOTAUR);
    CHECK(test_map[1 * 4 + 2] == EMPTY);
}

TEST_CASE("charge_minotaur stops on the first step when it catches the player") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, MINOTAUR, PLAYER, EMPTY,
        EMPTY, EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 4; height = 3;
    int my = 1, mx = 1;
    CHECK(charge_minotaur(&my, &mx, 1, 2, RIGHT) == CAUGHT_PLAYER);
    CHECK(my == 1); CHECK(mx == 2);
    CHECK(test_map[1 * 4 + 1] == EMPTY);
    CHECK(test_map[1 * 4 + 2] == MINOTAUR);
    CHECK(test_map[1 * 4 + 3] == EMPTY);
}

TEST_CASE("charge_minotaur stops on the second step when it catches the player") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, MINOTAUR, EMPTY, PLAYER, EMPTY,
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 5; height = 3;
    int my = 1, mx = 1;
    CHECK(charge_minotaur(&my, &mx, 1, 3, RIGHT) == CAUGHT_PLAYER);
    CHECK(my == 1); CHECK(mx == 3);
    CHECK(test_map[1 * 5 + 1] == EMPTY);
    CHECK(test_map[1 * 5 + 2] == EMPTY);
    CHECK(test_map[1 * 5 + 3] == MINOTAUR);
    CHECK(test_map[1 * 5 + 4] == EMPTY);
}

TEST_CASE("charge_minotaur destroys wall on second step and returns MOVED_WALL") {
    char test_map[] = {
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY,
        EMPTY, EMPTY, MINOTAUR, EMPTY, WALL,
        EMPTY, EMPTY, EMPTY, EMPTY, EMPTY
    };
    map = test_map; width = 5; height = 3;
    int my = 1, mx = 2;
    CHECK(charge_minotaur(&my, &mx, 0, 0, RIGHT) == MOVED_WALL);
    CHECK(my == 1); CHECK(mx == 4);
    CHECK(test_map[1 * 5 + 4] == MINOTAUR);
}

TEST_SUITE_END();

TEST_SUITE_BEGIN("Main loop tests");

TEST_CASE("main debug input reveals the full map without advancing the turn") {
    write_map_file("temp_week4_main_map.txt",
                   "W  W  W  W  W\n"
                   "W           W\n"
                   "W     P  M  W\n"
                   "W           W\n"
                   "W  W  W  W  W\n");

    const char expected_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, EMPTY, EMPTY, EMPTY, WALL,
        WALL, EMPTY, PLAYER, MINOTAUR, WALL,
        WALL, EMPTY, EMPTY, EMPTY, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    const char inputs[] = {'g', 4, '\0'};

    set_scripted_input(inputs);
    freed_map_snapshot.clear();

    CHECK(project_main_for_tests() == NO_ERROR);
    CHECK(freed_map_snapshot == std::string(expected_map, expected_map + sizeof(expected_map)));

    remove("temp_week4_main_map.txt");
}

TEST_SUITE_END();

/* tests for game.c */
TEST_SUITE_BEGIN("Game tests");

// Tests for check_win
TEST_CASE("check_win returns KEEP_GOING when player is inside the map") {
    width = 11;
    height = 12;
    // Player at a normal interior position
    CHECK(check_win(5, 5) == KEEP_GOING);
}

TEST_CASE("check_win returns YOU_WIN when player reaches a boundary opening") {
    width = 11;
    height = 12;
    CHECK(check_win(0, 0) == YOU_WIN);
}

TEST_CASE("check_win returns YOU_WIN when player y is below the map") {
    width = 11;
    height = 12;
    // y >= height means the player has escaped downward
    CHECK(check_win(12, 5) == YOU_WIN);
}

TEST_CASE("check_win returns YOU_WIN when player y is above the map") {
    width = 11;
    height = 12;
    // y < 0 means the player has escaped upward
    CHECK(check_win(-1, 5) == YOU_WIN);
}

TEST_CASE("check_win returns YOU_WIN when player x is past the right edge") {
    width = 11;
    height = 12;
    // x >= width means the player has escaped to the right
    CHECK(check_win(5, 11) == YOU_WIN);
}

TEST_CASE("check_win returns YOU_WIN when player x is past the left edge") {
    width = 11;
    height = 12;
    // x < 0 means the player has escaped to the left
    CHECK(check_win(5, -1) == YOU_WIN);
}

// Tests for check_loss
TEST_CASE("check_loss returns KEEP_GOING when positions are completely different") {
    // Player and Minotaur are far apart
    CHECK(check_loss(5, 5, 9, 8) == KEEP_GOING);
}

TEST_CASE("check_loss returns KEEP_GOING when only y coordinates match") {
    // Same row but different column is not a catch
    CHECK(check_loss(5, 5, 5, 8) == KEEP_GOING);
}

TEST_CASE("check_loss returns KEEP_GOING when only x coordinates match") {
    // Same column but different row is not a catch
    CHECK(check_loss(5, 5, 9, 5) == KEEP_GOING);
}

TEST_CASE("check_loss returns YOU_LOSE when player and Minotaur are on the same tile") {
    // Identical positions mean the player has been caught
    CHECK(check_loss(5, 5, 5, 5) == YOU_LOSE);
}

TEST_SUITE_END();
