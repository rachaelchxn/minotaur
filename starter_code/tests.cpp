// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2026

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <stdio.h>

// make sure not to modify anything in this extern block
extern "C"{
#include "defines.h"
#include "map.h"
#include "character.h"
#include "game.h"
char *map = NULL;
int width, height;
}
static void set_test_map(char *test_map, int h, int w) {
    map = test_map;
    height = h;
    width = w;
}

static void write_test_file(const char *filename, const char *contents) {
    FILE *fp = fopen(filename, "w");
    REQUIRE(fp != NULL);
    fputs(contents, fp);
    fclose(fp);
}

/**
 * This file is where you should put your tests for your code.
 * Your code must have tests that execute at least 85% of the code in
 * required functions for you to get full marks for the project.
 * Make sure to check out the course videos on automated testing for
 * more information about how to write tests.
 */

/* Tests for map.c */
TEST_SUITE_BEGIN("Map tests");
TEST_SUITE_BEGIN("Map tests");

TEST_CASE("load_map returns NULL for missing file") {
    int h = 0;
    int w = 0;

    char *loaded = load_map((char*)"file_that_does_not_exist.txt", &h, &w);
    CHECK(loaded == NULL);
}

TEST_CASE("load_map loads a simple valid map") {
    int h = 0;
    int w = 0;

    write_test_file("test_map_valid.txt",
                    "W W W\n"
                    "W P W\n"
                    "W M W\n");

    char *loaded = load_map((char*)"test_map_valid.txt", &h, &w);

    CHECK(loaded != NULL);
    CHECK(h == 3);
    CHECK(w == 3);

    if (loaded != NULL) {
        CHECK(loaded[0] == WALL);
        CHECK(loaded[4] == PLAYER);
        CHECK(loaded[7] == MINOTAUR);
        free(loaded);
    }

    remove("test_map_valid.txt");
}

TEST_SUITE_END();
// Tests for load_map
TEST_CASE("A test for load_map") {
    CHECK(0 == 0);
}

TEST_SUITE_END();

/* tests for character.c */
TEST_SUITE_BEGIN("Character tests");

TEST_CASE("move_character moves player right into empty space") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL,
            WALL, PLAYER, EMPTY, EMPTY, WALL,
            WALL, WALL, WALL, WALL, WALL
    };

    int y = 1;
    int x = 1;

    set_test_map(test_map, 3, 5);

    CHECK(move_character(&y, &x, RIGHT, PLAYER) == MOVED_OKAY);
    CHECK(y == 1);
    CHECK(x == 2);
    CHECK(map[1 * width + 1] == EMPTY);
    CHECK(map[1 * width + 2] == PLAYER);
}

TEST_CASE("move_character returns MOVED_WALL when hitting wall") {
    char test_map[] = {
            WALL, WALL, WALL,
            WALL, PLAYER, WALL,
            WALL, WALL, WALL
    };

    int y = 1;
    int x = 1;

    set_test_map(test_map, 3, 3);

    CHECK(move_character(&y, &x, LEFT, PLAYER) == MOVED_WALL);
    CHECK(y == 1);
    CHECK(x == 1);
    CHECK(map[1 * width + 1] == PLAYER);
}

TEST_CASE("move_character returns MOVED_WALL when leaving map") {
    char test_map[] = {
            PLAYER, EMPTY,
            EMPTY, EMPTY
    };

    int y = 0;
    int x = 0;

    set_test_map(test_map, 2, 2);

    CHECK(move_character(&y, &x, UP, PLAYER) == MOVED_WALL);
    CHECK(y == 0);
    CHECK(x == 0);
}

TEST_CASE("move_character returns MOVED_INVALID_DIRECTION for bad input") {
    char test_map[] = {
            WALL, WALL, WALL,
            WALL, PLAYER, WALL,
            WALL, WALL, WALL
    };

    int y = 1;
    int x = 1;

    set_test_map(test_map, 3, 3);

    CHECK(move_character(&y, &x, 'q', PLAYER) == MOVED_INVALID_DIRECTION);
    CHECK(y == 1);
    CHECK(x == 1);
}

TEST_CASE("locate_character finds player") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL,
            WALL, PLAYER, EMPTY, MINOTAUR, WALL,
            WALL, EMPTY, EMPTY, EMPTY, WALL,
            WALL, WALL, WALL, WALL, WALL
    };

    int py = -1;
    int px = -1;

    set_test_map(test_map, 4, 5);

    CHECK(locate_character(PLAYER, &py, &px) == FOUND_CHARACTER);
    CHECK(py == 1);
    CHECK(px == 1);
}

TEST_CASE("locate_character finds minotaur") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL,
            WALL, PLAYER, EMPTY, MINOTAUR, WALL,
            WALL, EMPTY, EMPTY, EMPTY, WALL,
            WALL, WALL, WALL, WALL, WALL
    };

    int my = -1;
    int mx = -1;

    set_test_map(test_map, 4, 5);

    CHECK(locate_character(MINOTAUR, &my, &mx) == FOUND_CHARACTER);
    CHECK(my == 1);
    CHECK(mx == 3);
}

TEST_CASE("locate_character returns missing when character is not present") {
    char test_map[] = {
            WALL, WALL, WALL,
            WALL, EMPTY, WALL,
            WALL, WALL, WALL
    };

    int y = -1;
    int x = -1;

    set_test_map(test_map, 3, 3);

    CHECK(locate_character(PLAYER, &y, &x) == 0);
}

TEST_CASE("sees_player returns RIGHT when player is visible on same row") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL,
            WALL, MINOTAUR, EMPTY, PLAYER, WALL,
            WALL, WALL, WALL, WALL, WALL
    };

    set_test_map(test_map, 3, 5);

    CHECK(sees_player(1, 3, 1, 1) == RIGHT);
}

TEST_CASE("sees_player returns LEFT when player is visible on same row") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL,
            WALL, PLAYER, EMPTY, MINOTAUR, WALL,
            WALL, WALL, WALL, WALL, WALL
    };

    set_test_map(test_map, 3, 5);

    CHECK(sees_player(1, 1, 1, 3) == LEFT);
}

TEST_CASE("sees_player returns DOWN when player is visible on same column") {
    char test_map[] = {
            WALL, WALL, WALL,
            WALL, MINOTAUR, WALL,
            WALL, EMPTY, WALL,
            WALL, PLAYER, WALL,
            WALL, WALL, WALL
    };

    set_test_map(test_map, 5, 3);

    CHECK(sees_player(3, 1, 1, 1) == DOWN);
}

TEST_CASE("sees_player returns UP when player is visible on same column") {
    char test_map[] = {
            WALL, WALL, WALL,
            WALL, PLAYER, WALL,
            WALL, EMPTY, WALL,
            WALL, MINOTAUR, WALL,
            WALL, WALL, WALL
    };

    set_test_map(test_map, 5, 3);

    CHECK(sees_player(1, 1, 3, 1) == UP);
}

TEST_CASE("sees_player returns SEES_NOTHING when wall blocks row") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL, WALL,
            WALL, MINOTAUR, EMPTY, WALL, PLAYER, WALL,
            WALL, WALL, WALL, WALL, WALL, WALL
    };

    set_test_map(test_map, 3, 6);

    CHECK(sees_player(1, 4, 1, 1) == SEES_NOTHING);
}

TEST_CASE("sees_player returns SEES_NOTHING when not same row or column") {
    char test_map[] = {
            WALL, WALL, WALL, WALL,
            WALL, MINOTAUR, EMPTY, WALL,
            WALL, EMPTY, PLAYER, WALL,
            WALL, WALL, WALL, WALL
    };

    set_test_map(test_map, 4, 4);

    CHECK(sees_player(2, 2, 1, 1) == SEES_NOTHING);
}

TEST_CASE("charge_minotaur moves two spaces when path is clear") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL, WALL,
            WALL, MINOTAUR, EMPTY, EMPTY, PLAYER, WALL,
            WALL, WALL, WALL, WALL, WALL, WALL
    };

    int my = 1;
    int mx = 1;

    set_test_map(test_map, 3, 6);

    CHECK(charge_minotaur(&my, &mx, 1, 4, RIGHT) == MOVED_OKAY);
    CHECK(my == 1);
    CHECK(mx == 3);
    CHECK(map[1 * width + 1] == EMPTY);
    CHECK(map[1 * width + 3] == MINOTAUR);
}

TEST_CASE("charge_minotaur stops after first step if it catches player") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL,
            WALL, MINOTAUR, PLAYER, EMPTY, WALL,
            WALL, WALL, WALL, WALL, WALL
    };

    int my = 1;
    int mx = 1;

    set_test_map(test_map, 3, 5);

    CHECK(charge_minotaur(&my, &mx, 1, 2, RIGHT) == MOVED_OKAY);
    CHECK(my == 1);
    CHECK(mx == 2);
}

TEST_CASE("charge_minotaur breaks wall when second step hits wall") {
    char test_map[] = {
            WALL, WALL, WALL, WALL, WALL, WALL,
            WALL, MINOTAUR, EMPTY, WALL, PLAYER, WALL,
            WALL, WALL, WALL, WALL, WALL, WALL
    };

    int my = 1;
    int mx = 1;

    set_test_map(test_map, 3, 6);

    CHECK(charge_minotaur(&my, &mx, 1, 4, RIGHT) == MOVED_WALL);
    CHECK(my == 1);
    CHECK(mx == 2);
    CHECK(map[1 * width + 3] == EMPTY);
}

TEST_CASE("charge_minotaur breaks wall when first step hits wall") {
    char test_map[] = {
            WALL, WALL, WALL, WALL,
            WALL, MINOTAUR, WALL, WALL,
            WALL, WALL, WALL, WALL
    };

    int my = 1;
    int mx = 1;

    set_test_map(test_map, 3, 4);

    CHECK(charge_minotaur(&my, &mx, 1, 3, RIGHT) == MOVED_WALL);
    CHECK(my == 1);
    CHECK(mx == 1);
    CHECK(map[1 * width + 2] == EMPTY);
}
TEST_SUITE_END();

/* tests for game.c */
TEST_SUITE_BEGIN("Game tests");

TEST_CASE("check_loss returns YOU_LOSE when player and minotaur are at same location") {
    CHECK(check_loss(2, 3, 2, 3) == YOU_LOSE);
}

TEST_CASE("check_loss returns KEEP_GOING when player and minotaur are at different locations") {
    CHECK(check_loss(2, 3, 1, 3) == KEEP_GOING);
    CHECK(check_loss(2, 3, 2, 4) == KEEP_GOING);
}

TEST_CASE("check_win returns YOU_WIN when player leaves left side of map") {
    width = 6;
    height = 4;
    CHECK(check_win(1, -1) == YOU_WIN);
}

TEST_CASE("check_win returns YOU_WIN when player leaves right side of map") {
    width = 6;
    height = 4;
    CHECK(check_win(1, 6) == YOU_WIN);
}

TEST_CASE("check_win returns YOU_WIN when player leaves top of map") {
    width = 6;
    height = 4;
    CHECK(check_win(-1, 2) == YOU_WIN);
}

TEST_CASE("check_win returns YOU_WIN when player leaves bottom of map") {
    width = 6;
    height = 4;
    CHECK(check_win(4, 2) == YOU_WIN);
}

TEST_CASE("check_win returns KEEP_GOING when player is still inside map") {
    width = 6;
    height = 4;
    CHECK(check_win(0, 0) == KEEP_GOING);
    CHECK(check_win(2, 3) == KEEP_GOING);
    CHECK(check_win(3, 5) == KEEP_GOING);
}
TEST_CASE("check_loss returns YOU_LOSE when player and minotaur are at same location") {
    CHECK(check_loss(2, 3, 2, 3) == YOU_LOSE);
}

TEST_CASE("check_loss returns KEEP_GOING when player and minotaur are at different locations") {
    CHECK(check_loss(2, 3, 1, 3) == KEEP_GOING);
    CHECK(check_loss(2, 3, 2, 4) == KEEP_GOING);
}

TEST_CASE("check_loss returns YOU_LOSE for other same position cases") {
    CHECK(check_loss(0, 0, 0, 0) == YOU_LOSE);
    CHECK(check_loss(3, 5, 3, 5) == YOU_LOSE);
}

TEST_SUITE_END();