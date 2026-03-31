// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <stdio.h>
#include <stdlib.h>

// make sure not to modify anything in this extern block
extern "C"{
#include "defines.h"
#include "map.h"
#include "character.h"
#include "game.h"
    char *map = NULL;
    int width, height;
}

// This helper creates a temporary test map for each test case.
void set_test_map(const char* map_data, int h, int w) {
    width = w;
    height = h;
    map = new char[h * w];
    for (int i = 0; i < h * w; i++) {
        map[i] = map_data[i];
    }
}

// This helper frees the temporary test map after each test.
void cleanup_test_map() {
    delete[] map;
    map = NULL;
}

/**
 * This file contains tests for all required project functions.
 * The tests cover both normal behavior and edge cases.
 */

/* Tests for map.c */
TEST_SUITE_BEGIN("Map tests");

TEST_CASE("locate_character finds player and minotaur") {
    // Check that locate_character finds both the player and the Minotaur
    // and stores the correct coordinates.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, PLAYER, EMPTY,
        WALL, MINOTAUR, WALL
    };
    set_test_map(test_map, 3, 3);

    int y = -1;
    int x = -1;

    CHECK(locate_character(PLAYER, &y, &x) == FOUND_CHARACTER);
    CHECK(y == 1);
    CHECK(x == 1);

    CHECK(locate_character(MINOTAUR, &y, &x) == FOUND_CHARACTER);
    CHECK(y == 2);
    CHECK(x == 1);

    cleanup_test_map();
}

TEST_CASE("locate_character finds a wall tile") {
    // Check that locate_character works for other map characters as well.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, PLAYER, EMPTY,
        WALL, MINOTAUR, WALL
    };
    set_test_map(test_map, 3, 3);

    int y = -1;
    int x = -1;

    CHECK(locate_character(WALL, &y, &x) == FOUND_CHARACTER);
    CHECK(y == 0);
    CHECK(x == 0);

    cleanup_test_map();
}

TEST_CASE("locate_character returns CHARACTER_NOT_FOUND when missing") {
    // Check that locate_character returns CHARACTER_NOT_FOUND
    // when the requested character is not in the map.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, EMPTY, EMPTY,
        WALL, EMPTY, WALL
    };
    set_test_map(test_map, 3, 3);

    int y = 7;
    int x = 8;

    CHECK(locate_character(PLAYER, &y, &x) == CHARACTER_NOT_FOUND);
    CHECK(y == 7);
    CHECK(x == 8);

    cleanup_test_map();
}

TEST_CASE("load_map loads a valid file") {
    // Check that load_map reads the correct dimensions and contents from a valid file.
    FILE* fp = fopen("test_map.txt", "w");
    REQUIRE(fp != NULL);

    fprintf(fp,
            "#####\n"
            "#@..#\n"
            "#.M.#\n"
            "#####\n");
    fclose(fp);

    int h = 0;
    int w = 0;
    char* loaded = load_map((char*)"test_map.txt", &h, &w);

    REQUIRE(loaded != NULL);
    CHECK(h == 4);
    CHECK(w == 5);

    CHECK(loaded[0] == '#');
    CHECK(loaded[1] == '#');
    CHECK(loaded[1 * w + 1] == '@');
    CHECK(loaded[2 * w + 2] == 'M');
    CHECK(loaded[3 * w + 4] == '#');

    free(loaded);
    remove("test_map.txt");
}

TEST_CASE("load_map returns NULL for missing file") {
    // Check that load_map returns NULL when the file does not exist.
    int h = 0;
    int w = 0;

    CHECK(load_map((char*)"file_that_does_not_exist.txt", &h, &w) == NULL);
}

TEST_CASE("load_map loads a one-line file") {
    // Check that load_map works correctly for a map with only one row.
    FILE* fp = fopen("single_row_map.txt", "w");
    REQUIRE(fp != NULL);

    fprintf(fp, "#@M#\n");
    fclose(fp);

    int h = 0;
    int w = 0;
    char* loaded = load_map((char*)"single_row_map.txt", &h, &w);

    REQUIRE(loaded != NULL);
    CHECK(h == 1);
    CHECK(w == 4);

    CHECK(loaded[0] == '#');
    CHECK(loaded[1] == '@');
    CHECK(loaded[2] == 'M');
    CHECK(loaded[3] == '#');

    free(loaded);
    remove("single_row_map.txt");
}

TEST_CASE("load_map loads a map with one space between tiles") {
    // Check that load_map handles rows printed with one space between each tile.
    FILE* fp = fopen("spaced_map.txt", "w");
    REQUIRE(fp != NULL);

    fprintf(fp,
            "# @ . . #\n"
            "# . M . #\n"
            "# # # # #\n");
    fclose(fp);

    int h = 0;
    int w = 0;
    char* loaded = load_map((char*)"spaced_map.txt", &h, &w);

    REQUIRE(loaded != NULL);
    CHECK(h == 3);
    CHECK(w == 5);
    CHECK(loaded[0] == '#');
    CHECK(loaded[1] == '@');
    CHECK(loaded[2] == '.');
    CHECK(loaded[1 * w + 2] == 'M');
    CHECK(loaded[2 * w + 4] == '#');

    free(loaded);
    remove("spaced_map.txt");
}

TEST_CASE("load_map loads a map with two spaces between tiles") {
    // Check that load_map handles rows printed with two spaces between each tile.
    FILE* fp = fopen("double_spaced_map.txt", "w");
    REQUIRE(fp != NULL);

    fprintf(fp,
            "#  @  .  .  #\n"
            "#  .  M  .  #\n"
            "#  #  #  #  #\n");
    fclose(fp);

    int h = 0;
    int w = 0;
    char* loaded = load_map((char*)"double_spaced_map.txt", &h, &w);

    REQUIRE(loaded != NULL);
    CHECK(h == 3);
    CHECK(w == 5);
    CHECK(loaded[0] == '#');
    CHECK(loaded[1] == '@');
    CHECK(loaded[2] == '.');
    CHECK(loaded[1 * w + 2] == 'M');
    CHECK(loaded[2 * w + 4] == '#');

    free(loaded);
    remove("double_spaced_map.txt");
}

TEST_CASE("load_map returns NULL for an empty file") {
    // Check that load_map returns NULL when the file exists but contains no map data.
    FILE* fp = fopen("empty_map.txt", "w");
    REQUIRE(fp != NULL);
    fclose(fp);

    int h = 0;
    int w = 0;

    CHECK(load_map((char*)"empty_map.txt", &h, &w) == NULL);

    remove("empty_map.txt");
}

TEST_SUITE_END();

/* tests for character.c */
TEST_SUITE_BEGIN("Character tests");

TEST_CASE("sees_player returns caught when on same tile") {
    // Check that sees_player returns CAUGHT_PLAYER
    // when the player and Minotaur are on the same tile.
    CHECK(sees_player(2, 3, 2, 3) == CAUGHT_PLAYER);
}

TEST_CASE("sees_player sees player to the right") {
    // Check that sees_player detects the player to the right
    // when nothing blocks the path.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, PLAYER, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);

    CHECK(sees_player(1, 3, 1, 1) == RIGHT);

    cleanup_test_map();
}

TEST_CASE("sees_player sees player to the left") {
    // Check that sees_player detects the player to the left
    // when nothing blocks the path.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, PLAYER, EMPTY, MINOTAUR, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);

    CHECK(sees_player(1, 1, 1, 3) == LEFT);

    cleanup_test_map();
}

TEST_CASE("sees_player sees player above") {
    // Check that sees_player detects the player above
    // when nothing blocks the path.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, PLAYER, WALL,
        WALL, EMPTY, WALL,
        WALL, MINOTAUR, WALL,
        WALL, WALL, WALL
    };
    set_test_map(test_map, 5, 3);

    CHECK(sees_player(1, 1, 3, 1) == UP);

    cleanup_test_map();
}

TEST_CASE("sees_player sees player below") {
    // Check that sees_player detects the player below
    // when nothing blocks the path.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, MINOTAUR, WALL,
        WALL, EMPTY, WALL,
        WALL, PLAYER, WALL,
        WALL, WALL, WALL
    };
    set_test_map(test_map, 5, 3);

    CHECK(sees_player(3, 1, 1, 1) == DOWN);

    cleanup_test_map();
}

TEST_CASE("sees_player does not see through a wall horizontally") {
    // Check that sees_player returns SEES_NOTHING
    // when a wall blocks horizontal line of sight.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, WALL, PLAYER, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);

    CHECK(sees_player(1, 3, 1, 1) == SEES_NOTHING);

    cleanup_test_map();
}

TEST_CASE("sees_player does not see through a wall vertically") {
    // Check that sees_player returns SEES_NOTHING
    // when a wall blocks vertical line of sight.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, MINOTAUR, WALL,
        WALL, WALL, WALL,
        WALL, PLAYER, WALL,
        WALL, WALL, WALL
    };
    set_test_map(test_map, 5, 3);

    CHECK(sees_player(3, 1, 1, 1) == SEES_NOTHING);

    cleanup_test_map();
}

TEST_CASE("sees_player returns sees_nothing when not in same row or column") {
    // Check that sees_player returns SEES_NOTHING
    // when the player is not in the same row or column.
    const char test_map[] = {
        WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, WALL,
        WALL, EMPTY, PLAYER, WALL,
        WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 4, 4);

    CHECK(sees_player(2, 2, 1, 1) == SEES_NOTHING);

    cleanup_test_map();
}

TEST_CASE("move_character ignores invalid directions") {
    // Check that move_character returns MOVED_INVALID_DIRECTION
    // and leaves the map unchanged for an invalid direction.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, PLAYER, EMPTY,
        WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 3);

    int y = 1;
    int x = 1;

    CHECK(move_character(&y, &x, 'z', PLAYER) == MOVED_INVALID_DIRECTION);
    CHECK(y == 1);
    CHECK(x == 1);
    CHECK(map[1 * width + 1] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character does not move into a wall on the left") {
    // Check that move_character returns MOVED_WALL
    // when movement is blocked by a wall.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, PLAYER, EMPTY,
        WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 3);

    int y = 1;
    int x = 1;

    CHECK(move_character(&y, &x, LEFT, PLAYER) == MOVED_WALL);
    CHECK(y == 1);
    CHECK(x == 1);
    CHECK(map[1 * width + 1] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character does not move above the map") {
    // Check that move_character returns MOVED_WALL
    // when movement would go above the map.
    const char test_map[] = {
        PLAYER, EMPTY,
        EMPTY, EMPTY
    };
    set_test_map(test_map, 2, 2);

    int y = 0;
    int x = 0;

    CHECK(move_character(&y, &x, UP, PLAYER) == MOVED_WALL);
    CHECK(y == 0);
    CHECK(x == 0);
    CHECK(map[0] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character does not move below the map") {
    // Check that move_character returns MOVED_WALL
    // when movement would go below the map.
    const char test_map[] = {
        EMPTY, EMPTY,
        EMPTY, PLAYER
    };
    set_test_map(test_map, 2, 2);

    int y = 1;
    int x = 1;

    CHECK(move_character(&y, &x, DOWN, PLAYER) == MOVED_WALL);
    CHECK(y == 1);
    CHECK(x == 1);
    CHECK(map[1 * width + 1] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character does not move left of the map") {
    // Check that move_character returns MOVED_WALL
    // when movement would go left of the map.
    const char test_map[] = {
        PLAYER, EMPTY,
        EMPTY, EMPTY
    };
    set_test_map(test_map, 2, 2);

    int y = 0;
    int x = 0;

    CHECK(move_character(&y, &x, LEFT, PLAYER) == MOVED_WALL);
    CHECK(y == 0);
    CHECK(x == 0);
    CHECK(map[0] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character does not move right of the map") {
    // Check that move_character returns MOVED_WALL
    // when movement would go right of the map.
    const char test_map[] = {
        EMPTY, PLAYER,
        EMPTY, EMPTY
    };
    set_test_map(test_map, 2, 2);

    int y = 0;
    int x = 1;

    CHECK(move_character(&y, &x, RIGHT, PLAYER) == MOVED_WALL);
    CHECK(y == 0);
    CHECK(x == 1);
    CHECK(map[1] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character moves correctly to the right on open space") {
    // Check that move_character updates the coordinates and map correctly
    // when moving right into an empty tile.
    const char test_map[] = {
        WALL, WALL, WALL, WALL,
        WALL, PLAYER, EMPTY, WALL,
        WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 4);

    int y = 1;
    int x = 1;

    CHECK(move_character(&y, &x, RIGHT, PLAYER) == MOVED_OKAY);
    CHECK(y == 1);
    CHECK(x == 2);
    CHECK(map[1 * width + 1] == EMPTY);
    CHECK(map[1 * width + 2] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character moves correctly upward on open space") {
    // Check that move_character updates the coordinates and map correctly
    // when moving up into an empty tile.
    const char test_map[] = {
        WALL, EMPTY, WALL,
        WALL, PLAYER, WALL,
        WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 3);

    int y = 1;
    int x = 1;

    CHECK(move_character(&y, &x, UP, PLAYER) == MOVED_OKAY);
    CHECK(y == 0);
    CHECK(x == 1);
    CHECK(map[1 * width + 1] == EMPTY);
    CHECK(map[0 * width + 1] == PLAYER);

    cleanup_test_map();
}

TEST_CASE("move_character can move the minotaur too") {
    // Check that move_character works correctly for the Minotaur as well.
    const char test_map[] = {
        WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, WALL,
        WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 4);

    int y = 1;
    int x = 1;

    CHECK(move_character(&y, &x, RIGHT, MINOTAUR) == MOVED_OKAY);
    CHECK(y == 1);
    CHECK(x == 2);
    CHECK(map[1 * width + 1] == EMPTY);
    CHECK(map[1 * width + 2] == MINOTAUR);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur returns invalid for invalid direction") {
    // Check that charge_minotaur returns MOVED_INVALID_DIRECTION
    // for an invalid input direction.
    const char test_map[] = {
        WALL, WALL, WALL,
        WALL, MINOTAUR, WALL,
        WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 3);

    int y = 1;
    int x = 1;

    CHECK(charge_minotaur(&y, &x, 1, 1, 'z') == MOVED_INVALID_DIRECTION);
    CHECK(y == 1);
    CHECK(x == 1);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur moves two spaces when clear") {
    // Check that charge_minotaur moves two spaces when both spaces are open.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, EMPTY, EMPTY, WALL,
        WALL, WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 6);

    int y = 1;
    int x = 1;

    CHECK(charge_minotaur(&y, &x, 1, 4, RIGHT) == MOVED_OKAY);
    CHECK(y == 1);
    CHECK(x == 3);
    CHECK(map[1 * width + 3] == MINOTAUR);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur catches player on first step") {
    // Check that charge_minotaur returns CAUGHT_PLAYER
    // when the player is reached on the first step.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, PLAYER, EMPTY, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);

    int y = 1;
    int x = 1;

    CHECK(charge_minotaur(&y, &x, 1, 2, RIGHT) == CAUGHT_PLAYER);
    CHECK(y == 1);
    CHECK(x == 2);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur catches player on second step") {
    // Check that charge_minotaur returns CAUGHT_PLAYER
    // when the player is reached on the second step.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, PLAYER, EMPTY, WALL,
        WALL, WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 6);

    int y = 1;
    int x = 1;

    CHECK(charge_minotaur(&y, &x, 1, 3, RIGHT) == CAUGHT_PLAYER);
    CHECK(y == 1);
    CHECK(x == 3);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur hits wall on second step and moves into wall") {
    // Check that charge_minotaur returns MOVED_WALL
    // and moves into the wall tile when a wall is hit on the second step.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, WALL, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);

    int y = 1;
    int x = 1;

    CHECK(charge_minotaur(&y, &x, 1, 4, RIGHT) == MOVED_WALL);
    CHECK(y == 1);
    CHECK(x == 3);
    CHECK(map[1 * width + 3] == MINOTAUR);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur hits wall on first step going up") {
    // Check that charge_minotaur returns MOVED_WALL
    // and moves into the wall tile when a wall is hit on the first step going up.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, WALL, MINOTAUR, WALL, WALL,
        WALL, WALL, EMPTY, WALL, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 4, 5);

    int y = 1;
    int x = 2;

    CHECK(charge_minotaur(&y, &x, 0, 2, UP) == MOVED_WALL);
    CHECK(y == 0);
    CHECK(x == 2);
    CHECK(map[0 * width + 2] == MINOTAUR);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur hits wall on second step going down") {
    // Check that charge_minotaur returns MOVED_WALL
    // and moves into the wall tile when a wall is hit on the second step going down.
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, WALL, MINOTAUR, WALL, WALL,
        WALL, WALL, EMPTY, WALL, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 4, 5);

    int y = 1;
    int x = 2;

    CHECK(charge_minotaur(&y, &x, 3, 2, DOWN) == MOVED_WALL);
    CHECK(y == 3);
    CHECK(x == 2);
    CHECK(map[3 * width + 2] == MINOTAUR);

    cleanup_test_map();
}

TEST_CASE("charge_minotaur hits wall on first step going left") {
    // Check that charge_minotaur returns MOVED_WALL
    // and moves into the wall tile when a wall is hit on the first step going left.
    const char test_map[] = {
        WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, WALL,
        WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 4);

    int y = 1;
    int x = 1;

    CHECK(charge_minotaur(&y, &x, 1, 0, LEFT) == MOVED_WALL);
    CHECK(y == 1);
    CHECK(x == 0);
    CHECK(map[1 * width + 0] == MINOTAUR);

    cleanup_test_map();
}

TEST_SUITE_END();

/* tests for game.c */
TEST_SUITE_BEGIN("Game tests");

TEST_CASE("check_win returns KEEP_GOING when player is inside map") {
    // Check that check_win returns KEEP_GOING
    // when the player is still inside the playable area.
    width = 11;
    height = 12;

    CHECK(check_win(5, 5) == KEEP_GOING);
    CHECK(check_win(1, 1) == KEEP_GOING);
    CHECK(check_win(10, 9) == KEEP_GOING);
}

TEST_CASE("check_win returns YOU_WIN when player reaches boundary wall") {
    // Check that check_win returns YOU_WIN
    // when the player reaches the map boundary.
    width = 11;
    height = 12;

    CHECK(check_win(0, 5) == YOU_WIN);
    CHECK(check_win(11, 5) == YOU_WIN);
    CHECK(check_win(5, 0) == YOU_WIN);
    CHECK(check_win(5, 10) == YOU_WIN);
}

TEST_CASE("check_loss returns YOU_LOSE when minotaur catches player") {
    // Check that check_loss returns YOU_LOSE
    // when the player and Minotaur are on the same tile.
    CHECK(check_loss(5, 5, 5, 5) == YOU_LOSE);
    CHECK(check_loss(0, 0, 0, 0) == YOU_LOSE);
}

TEST_CASE("check_loss returns KEEP_GOING when player and minotaur differ") {
    // Check that check_loss returns KEEP_GOING
    // when the player and Minotaur are on different tiles.
    CHECK(check_loss(5, 5, 5, 6) == KEEP_GOING);
    CHECK(check_loss(5, 5, 4, 5) == KEEP_GOING);
    CHECK(check_loss(5, 5, 4, 6) == KEEP_GOING);
}

TEST_SUITE_END();