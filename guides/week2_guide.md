# Week 2 Guide — Move Characters

**Course:** APSC 142 – Introduction to Programming for Engineers II  
**Lab Week:** 10  
**Goal:** Implement character movement so the player can move and the Minotaur can chase.

---

## Table of Contents

1. [What Was Done This Week](#1-what-was-done-this-week)
2. [Files Changed](#2-files-changed)
3. [Function Details](#3-function-details)
   - [move_character()](#31-move_character)
   - [sees_player()](#32-sees_player)
   - [charge_minotaur()](#33-charge_minotaur)
4. [How to Build and Run](#4-how-to-build-and-run)
5. [How to Run the Tests](#5-how-to-run-the-tests)
6. [Test Cases Explained](#6-test-cases-explained)
   - [move_character tests](#61-move_character-tests)
   - [sees_player tests](#62-sees_player-tests)
   - [charge_minotaur tests](#63-charge_minotaur-tests)
7. [Key Concepts](#7-key-concepts)
8. [Common Mistakes to Avoid](#8-common-mistakes-to-avoid)

---

## 1. What Was Done This Week

Three functions were implemented:

| Function | File | Status |
|----------|------|--------|
| `move_character()` | `character.c` | Implemented |
| `sees_player()` | `character.c` | Implemented |
| `charge_minotaur()` | `character.c` | Implemented |

Unit tests for all three functions were added to `tests.cpp`.

These functions make the game interactive. After this week, the player can walk
through the maze, the Minotaur detects the player in a straight line, and then
charges two tiles at a time (breaking walls on impact).

---

## 2. Files Changed

### `character.c`
- Replaced the placeholder body of `move_character()` with direction validation,
  wall-collision checking, and map updates.
- Replaced the placeholder body of `sees_player()` with row/column line-of-sight
  scanning.
- Replaced the placeholder body of `charge_minotaur()` with a 2-step movement
  loop that destroys walls on impact.

### `tests.cpp`
- Added 6 unit tests for `move_character()`.
- Added 7 unit tests for `sees_player()`.
- Added 4 unit tests for `charge_minotaur()`.

No other files were modified. No new global variables were introduced.

---

## 3. Function Details

### 3.1 `move_character()`

**Location:** `character.c`, line 37  
**Prototype:** `int move_character(int *y, int *x, char direction, char character);`

**What it does:**  
Tries to move a character one tile in the given direction. Updates the map and
the coordinate pointers if the move succeeds. Returns a status code.

**How it works:**

```
1. Compute new_y, new_x from direction:
       UP    → new_y = *y - 1
       DOWN  → new_y = *y + 1
       LEFT  → new_x = *x - 1
       RIGHT → new_x = *x + 1
       else  → return MOVED_INVALID_DIRECTION

2. If map[new_y * width + new_x] == WALL → return MOVED_WALL

3. map[*y * width + *x] = EMPTY          (erase old position)
   map[new_y * width + new_x] = character (draw at new position)
   *y = new_y; *x = new_x               (update caller's coordinates)
   return MOVED_OKAY
```

**Return values:**

| Constant | Value | Meaning |
|----------|-------|---------|
| `MOVED_OKAY` | 0 | Move succeeded |
| `MOVED_WALL` | 1 | Blocked by a wall |
| `MOVED_INVALID_DIRECTION` | 2 | Direction not UP/DOWN/LEFT/RIGHT |

**Key point:** The coordinates are passed by pointer so the caller's variables
are updated automatically when the move succeeds.

---

### 3.2 `sees_player()`

**Location:** `character.c`, line 11  
**Prototype:** `char sees_player(int player_y, int player_x, int minotaur_y, int minotaur_x);`

**What it does:**  
Checks whether the Minotaur can see the player in a straight horizontal or
vertical line with no walls in between. Returns the direction the Minotaur must
look, or a special status code.

**How it works:**

```
1. Same tile?         → return CAUGHT_PLAYER

2. Same row (player_y == minotaur_y)?
       scan every cell between player_x and minotaur_x
       if any WALL found     → return SEES_NOTHING
       player is to the LEFT → return LEFT
       player is to the RIGHT→ return RIGHT

3. Same column (player_x == minotaur_x)?
       scan every cell between player_y and minotaur_y
       if any WALL found     → return SEES_NOTHING
       player is ABOVE       → return UP
       player is BELOW       → return DOWN

4. Different row AND column   → return SEES_NOTHING
```

**"Direction the Minotaur must look" explained:**

```
Minotaur at (row=1, col=4).  Player at (row=1, col=0).
Player is to the LEFT of the Minotaur → Minotaur looks LEFT → returns LEFT ('a')
```

The main loop stores this return value as `charge_direction` and then passes it
to `charge_minotaur()`, which moves the Minotaur in that direction each turn.

**Return values:**

| Value | Meaning |
|-------|---------|
| `SEES_NOTHING` (0) | Cannot see player |
| `CAUGHT_PLAYER` (1) | Same tile (already caught) |
| `LEFT` (`'a'`) | Player is to the left |
| `RIGHT` (`'d'`) | Player is to the right |
| `UP` (`'w'`) | Player is above |
| `DOWN` (`'s'`) | Player is below |

---

### 3.3 `charge_minotaur()`

**Location:** `character.c`, line 58  
**Prototype:** `int charge_minotaur(int *y, int *x, int player_y, int player_x, char charge_direction);`

**What it does:**  
Moves the Minotaur exactly `MINOTAUR_CHARGE_STEP_SIZE` (= 2) tiles in
`charge_direction`. If a wall is encountered during any step, the wall is
destroyed (replaced with `MINOTAUR`) and the charge stops immediately.

**How it works:**

```
1. Validate direction (UP/DOWN/LEFT/RIGHT)
   else → return MOVED_INVALID_DIRECTION

2. Repeat MINOTAUR_CHARGE_STEP_SIZE (2) times:
       a. Compute new_y, new_x (same delta as move_character)
       b. Remember if destination is a WALL
       c. Erase old position: map[*y * width + *x] = EMPTY
       d. Draw at new position: map[new_y * width + new_x] = MINOTAUR
       e. Update *y, *x
       f. If it was a WALL → return MOVED_WALL   (charge ends)

3. return MOVED_OKAY
```

**Wall destruction example:**

```
Before charge RIGHT:          After charge RIGHT (wall at x=3):
. . M . W . .                 . . . M . . .
      ↑                             ↑
  Minotaur at x=2           Minotaur moved INTO former wall at x=3
                             MOVED_WALL is returned → charge stops
```

**Return values:**

| Constant | Value | Meaning |
|----------|-------|---------|
| `MOVED_OKAY` | 0 | Moved 2 tiles with no wall hit |
| `MOVED_WALL` | 1 | Hit and destroyed a wall |
| `MOVED_INVALID_DIRECTION` | 2 | Invalid direction given |

---

## 4. How to Build and Run

### In CLion

1. Open the project folder in CLion.
2. Enable terminal emulation (**Edit Configurations → Emulate terminal in output console**).
3. Select the `project` run target and click **Run** (or `Shift+F10`).

### What you will see now (compared to Week 1)

| Feature | Week 1 | Week 2 |
|---------|--------|--------|
| Map displayed | ✓ | ✓ |
| Player moves with `w`/`a`/`s`/`d` | ✗ | ✓ |
| Minotaur wanders randomly | ✗ | ✓ |
| Minotaur charges when it sees player | ✗ | ✓ |
| Win/lose detection | ✓ | ✓ |

Press `w`, `a`, `s`, `d` to move. The Minotaur will start charging once you enter
the same row or column with a clear path between you.

---

## 5. How to Run the Tests

The tests use the **doctest** framework (included as `doctest.h`).

### In CLion

1. Select the **tests** run target in the dropdown (not `project`).
2. Click **Run**.

### Expected output (all tests passing)

```
[doctest] doctest version is "2.x.x"
[doctest] run with "--help" for options
===============================================================================
[doctest] test cases: 28 | 28 passed | 0 failed | 0 skipped
[doctest] assertions: 43 | 43 passed | 0 failed |
[doctest] Status: SUCCESS!
```

---

## 6. Test Cases Explained

### 6.1 `move_character` Tests

All tests set up a 3×3 map with the character at the centre `(1, 1)`.

| # | Test name | Direction | Expected return | Expected position |
|---|-----------|-----------|-----------------|-------------------|
| 1 | Invalid direction `'z'` | `'z'` | `MOVED_INVALID_DIRECTION` | unchanged `(1,1)` |
| 2 | Wall above | `UP` | `MOVED_WALL` | unchanged `(1,1)` |
| 3 | Move UP into empty | `UP` | `MOVED_OKAY` | `(0,1)` |
| 4 | Move DOWN into empty | `DOWN` | `MOVED_OKAY` | `(2,1)` |
| 5 | Move LEFT into empty | `LEFT` | `MOVED_OKAY` | `(1,0)` |
| 6 | Move RIGHT into empty | `RIGHT` | `MOVED_OKAY` | `(1,2)` |

Tests 3–6 also verify the map array is updated correctly (old cell → `EMPTY`,
new cell → `PLAYER`).

---

### 6.2 `sees_player` Tests

| # | Test name | Setup | Expected |
|---|-----------|-------|----------|
| 1 | Same tile | player and Minotaur at `(0,1)` | `CAUGHT_PLAYER` |
| 2 | Player left, clear | player at `x=0`, Minotaur at `x=4`, same row | `LEFT` |
| 3 | Player right, clear | player at `x=4`, Minotaur at `x=0`, same row | `RIGHT` |
| 4 | Player above, clear | player at `y=0`, Minotaur at `y=2`, same column | `UP` |
| 5 | Player below, clear | player at `y=2`, Minotaur at `y=0`, same column | `DOWN` |
| 6 | Wall in same row | `WALL` at `x=2` between them | `SEES_NOTHING` |
| 7 | Different row & column | `(1,1)` vs `(2,2)` | `SEES_NOTHING` |

Test 6 is the key edge case: being in the same row is not enough if a wall
blocks the line of sight.

---

### 6.3 `charge_minotaur` Tests

| # | Test name | Setup | Expected return | Final Minotaur position |
|---|-----------|-------|-----------------|-------------------------|
| 1 | Invalid direction | `'z'` | `MOVED_INVALID_DIRECTION` | unchanged |
| 2 | Two clear tiles | Minotaur at `(1,2)`, 2 clear spaces to right | `MOVED_OKAY` | `(1,4)` |
| 3 | Wall on first step | Minotaur at `(1,2)`, WALL at `(1,3)` | `MOVED_WALL` | `(1,3)` |
| 4 | Wall on second step | Minotaur at `(1,2)`, WALL at `(1,4)` | `MOVED_WALL` | `(1,4)` |

Tests 3 and 4 also verify that the former wall cell now contains `MINOTAUR`
and the old cell now contains `EMPTY`.

---

## 7. Key Concepts

### Direction constants (defined in `defines.h`)

```c
#define UP    'w'
#define DOWN  's'
#define LEFT  'a'
#define RIGHT 'd'
```

These are the same characters the player types to move. The Minotaur uses the
same direction values when it charges.

### Passing coordinates by pointer

`move_character` and `charge_minotaur` take `int *y` and `int *x` so they can
update the caller's variables directly:

```c
int player_y = 5, player_x = 5;
move_character(&player_y, &player_x, UP, PLAYER);
// player_y is now 4 if the move succeeded
```

### 1D map index formula (same as Week 1)

```
index = y * width + x
```

### `MINOTAUR_CHARGE_STEP_SIZE`

Defined in `defines.h` as `2`. `charge_minotaur` loops exactly this many times,
so if the constant ever changes the function automatically adjusts.

### How the game loop uses these functions (from `apsc142project.c`)

```
Each turn:
  1. print_map()
  2. getch() → player input
  3. update_minotaur():
       a. sees_player() → if line of sight, set charge_direction
       b. charge_minotaur() if charge is active, else move randomly
  4. move_character() for player
  5. check_loss() / check_win()
```

---

## 8. Common Mistakes to Avoid

| Mistake | Correct approach |
|---------|-----------------|
| Updating `*y` / `*x` before checking the wall | Check the wall first, then update |
| Using `map[y][x]` (2D syntax) | Use `map[y * width + x]` |
| Returning `MOVED_OKAY` from `charge_minotaur` when a wall was hit | Only return `MOVED_OKAY` after the full loop completes without a wall |
| Checking `sees_player` at adjacent cells only | Scan every cell between the two characters, not just the immediate neighbour |
| Forgetting to set old cell to `EMPTY` in `move_character` | Always clear old position before drawing at new position |
| Using literal `'w'`/`'a'`/`'s'`/`'d'` instead of `UP`/`LEFT`/`DOWN`/`RIGHT` | Always use the constants from `defines.h` |
