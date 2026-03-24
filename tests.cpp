// APSC 142 Engineering Programming Project Starter Code
// Copyright Sean Kauffman 2024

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

void set_test_map(const char* map_data, int h, int w) {
    width = w;
    height = h;
    map = new char[h * w];
    for (int i = 0; i < h * w; i++) {
        map[i] = map_data[i];
    }
}

void cleanup_test_map() {
    delete[] map;
    map = NULL;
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
TEST_CASE("locate_character finds player and minotaur") {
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

TEST_CASE("locate_character returns CHARACTER_NOT_FOUND when missing") {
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

// Tests for load_map
TEST_CASE("A test for load_map") {
    CHECK(0 == 0);
}

// Tests for is_wall

TEST_SUITE_END();

/* tests for character.c */
TEST_SUITE_BEGIN("Character tests");
TEST_CASE("sees_player returns caught when on same tile") {
    CHECK(sees_player(2, 3, 2, 3) == CAUGHT_PLAYER);
}

TEST_CASE("sees_player sees player to the right") {
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, EMPTY, PLAYER, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);
    CHECK(sees_player(1, 3, 1, 1) == RIGHT);
    cleanup_test_map();
}

TEST_CASE("sees_player sees left") {
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, PLAYER, EMPTY, MINOTAUR, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);
    CHECK(sees_player(1, 1, 1, 3) == LEFT);
    cleanup_test_map();
}

TEST_CASE("sees_player sees up") {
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

TEST_CASE("sees_player sees down") {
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

TEST_CASE("sees_player does not see through walls") {
    const char test_map[] = {
        WALL, WALL, WALL, WALL, WALL,
        WALL, MINOTAUR, WALL, PLAYER, WALL,
        WALL, WALL, WALL, WALL, WALL
    };
    set_test_map(test_map, 3, 5);
    CHECK(sees_player(1, 3, 1, 1) == SEES_NOTHING);
    cleanup_test_map();
}

TEST_CASE("sees_player returns sees_nothing when not same row or column") {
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

TEST_CASE("move_character does not move into a wall") {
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

TEST_CASE("move_character moves correctly on open space") {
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
TEST_CASE("charge_minotaur moves two spaces when clear") {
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

    cleanup_test_map();
}

TEST_CASE("charge_minotaur catches player on first step") {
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

TEST_CASE("charge_minotaur breaks wall when hit") {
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

TEST_CASE("charge_minotaur breaks wall going up") {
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

    cleanup_test_map();
}

TEST_CASE("charge_minotaur breaks wall going down") {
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

    cleanup_test_map();
}
TEST_SUITE_END();

/* tests for game.c */
TEST_SUITE_BEGIN("Game tests");

// tests for check_win
TEST_CASE("check_win returns KEEP_GOING when player is inside map") {
    width = 11;
    height = 12;

    CHECK(check_win(5, 5) == KEEP_GOING);
    CHECK(check_win(1, 1) == KEEP_GOING);
    CHECK(check_win(10, 9) == KEEP_GOING);
}

TEST_CASE("check_win returns YOU_WIN when player leaves map") {
    width = 11;
    height = 12;

    CHECK(check_win(-1, 5) == YOU_WIN);
    CHECK(check_win(12, 5) == YOU_WIN);
    CHECK(check_win(5, -1) == YOU_WIN);
    CHECK(check_win(5, 11) == YOU_WIN);
}

// test for check_loss
TEST_CASE("check_loss returns YOU_LOSE when minotaur catches player") {
    CHECK(check_loss(5, 5, 5, 5) == YOU_LOSE);
    CHECK(check_loss(0, 0, 0, 0) == YOU_LOSE);
}

TEST_CASE("check_loss returns KEEP_GOING when player and minotaur differ") {
    CHECK(check_loss(5, 5, 5, 6) == KEEP_GOING);
    CHECK(check_loss(5, 5, 4, 5) == KEEP_GOING);
    CHECK(check_loss(5, 5, 4, 6) == KEEP_GOING);
}

TEST_SUITE_END();