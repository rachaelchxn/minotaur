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

/**
 * This file is where you should put your tests for your code.
 * Your code must have tests that execute at least 85% of the code in
 * required functions for you to get full marks for the project.
 * Make sure to check out the course videos on automated testing for
 * more information about how to write tests.
 */

/* Tests for map.c */
TEST_SUITE_BEGIN("Map tests");

// Tests for load_map
TEST_CASE("A test for load_map") {
    CHECK(0 == 0);
}

// Tests for is_wall

TEST_SUITE_END();

/* tests for character.c */
TEST_SUITE_BEGIN("Character tests");

// tests for sees_player

// tests for move_character

// tests for charge_minotaur

/* tests for game.c */
TEST_SUITE_BEGIN("Game tests");

// tests for check_win
TEST_CASE("check_win returns KEEP_GOING when player is inside map") {
    width = 11;
    height = 12;

    CHECK(check_win(5, 5) == KEEP_GOING);
    CHECK(check_win(0, 0) == KEEP_GOING);
    CHECK(check_win(11, 10) == KEEP_GOING);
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