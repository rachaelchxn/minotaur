# Week 1 Guide — Print the Map

**Course:** APSC 142 – Introduction to Programming for Engineers II  
**Lab Week:** 09  
**Goal:** Display the labyrinth map on the terminal.

---

## Table of Contents

1. [What Was Done This Week](#1-what-was-done-this-week)
2. [Files Changed](#2-files-changed)
3. [Function Details](#3-function-details)
   - [print_map()](#31-print_map)
   - [check_win()](#32-check_win)
   - [check_loss()](#33-check_loss)
4. [How to Build and Run](#4-how-to-build-and-run)
5. [How to Run the Tests](#5-how-to-run-the-tests)
6. [Test Cases Explained](#6-test-cases-explained)
   - [print_map smoke test](#61-print_map-smoke-test)
   - [check_win tests](#62-check_win-tests)
   - [check_loss tests](#63-check_loss-tests)
7. [Key Concepts and Data Layout](#7-key-concepts-and-data-layout)
8. [Common Mistakes to Avoid](#8-common-mistakes-to-avoid)

---

## 1. What Was Done This Week

Three functions were implemented:

| Function | File | Status |
|----------|------|--------|
| `print_map()` | `map.c` | Implemented |
| `check_win()` | `game.c` | Implemented |
| `check_loss()` | `game.c` | Implemented |

Unit tests for all three functions were added to `tests.cpp`.

These are the foundation of the game loop. Every turn, `print_map()` shows the current
state of the labyrinth, and `check_win()` / `check_loss()` decide whether the game continues.

---

## 2. Files Changed

### `map.c`
- Replaced the placeholder body of `print_map()` with a double `for` loop that
  iterates over every tile and calls `printc()` to print it with colour.

### `game.c`
- Added `#include <stdio.h>` (required for `printf`).
- Replaced the placeholder body of `check_win()` with a boundary check.
- Replaced the placeholder body of `check_loss()` with a position comparison.

### `tests.cpp`
- Added 1 smoke test for `print_map()`.
- Added 6 unit tests for `check_win()`.
- Added 4 unit tests for `check_loss()`.

No other files were modified. No new global variables were introduced.

---

## 3. Function Details

### 3.1 `print_map()`

**Location:** `map.c`, line 39  
**Prototype:** `void print_map(void);` (declared in `map.h`)

**What it does:**  
Prints the entire map to the terminal, one row per line. Each symbol is printed
with a colour (blue for walls, yellow for the player, magenta for the Minotaur,
white for empty space). Symbols are separated by one space.

**How it works:**

```
For y = 0 to height - 1:          <- each row
    For x = 0 to width - 1:       <- each column in that row
        printc( map[y * width + x] )   <- print symbol with colour
        printf(" ")                    <- one space separator
    printf("\n")                   <- newline at end of row
```

**The 1D index formula:**  
The map is stored as a flat array. To access row `y`, column `x`:

```
index = y * width + x
```

Example for a 3-wide map:

```
Index: 0  1  2   <- row 0  (y=0)
       3  4  5   <- row 1  (y=1)
       6  7  8   <- row 2  (y=2)
```

**Expected terminal output (hardcoded 11x12 map):**

```
W W W W W W W W W W W
W                   W
W   W W   W   W W   W
W   W           W   W
W   W   W W W   W   W
W         P     W   W
W   W   W W W   W   W
W   W           W   W
W   W W   W   W W   W
W         W     M   W
W                   W
W W W W W W W W W W W
```

Colours used (defined in `colours.h`):
- `W` → Blue (`BLUE = 1`)
- `P` → Yellow (`YELLOW = 6`)
- `M` → Magenta (`MAGENTA = 13`)
- ` ` → White (`WHITE = 15`)

---

### 3.2 `check_win()`

**Location:** `game.c`, line 12  
**Prototype:** `int check_win(int player_y, int player_x);` (declared in `game.h`)

**What it does:**  
Returns `YOU_WIN` (1) if the player has stepped outside the map boundaries, which
means they escaped through a hole the Minotaur broke in the outer wall.
Otherwise returns `KEEP_GOING` (0).

**Win condition (from project description):**
> "The player wins the game when they escape through a hole in the outer wall."
> "To check if the win condition has been met, check if the player has moved outside the boundaries of the map."

**Logic:**

```
if player_y < 0        -> escaped upward    -> YOU_WIN
if player_y >= height  -> escaped downward  -> YOU_WIN
if player_x < 0        -> escaped leftward  -> YOU_WIN
if player_x >= width   -> escaped rightward -> YOU_WIN
otherwise              -> still inside      -> KEEP_GOING
```

**Win message printed (exact string required by project):**
```
Congratulations! You win!
```

**Return values (defined in `game.h`):**

| Constant | Value | Meaning |
|----------|-------|---------|
| `KEEP_GOING` | 0 | Game continues |
| `YOU_WIN` | 1 | Player has escaped |

---

### 3.3 `check_loss()`

**Location:** `game.c`, line 21  
**Prototype:** `int check_loss(int player_y, int player_x, int minotaur_y, int minotaur_x);`

**What it does:**  
Returns `YOU_LOSE` (1) if the player and the Minotaur are on the exact same tile.
Otherwise returns `KEEP_GOING` (0).

**Loss condition (from project description):**
> "The player loses if they are caught by the Minotaur."

**Logic:**

```
if player_y == minotaur_y  AND  player_x == minotaur_x
    -> same tile -> YOU_LOSE
otherwise
    -> different tiles -> KEEP_GOING
```

**Note:** Both coordinates must match. Same row only, or same column only, is NOT a loss.

**Loss message printed (exact string required by project):**
```
Sorry, you lose.
```

**Return values (defined in `game.h`):**

| Constant | Value | Meaning |
|----------|-------|---------|
| `KEEP_GOING` | 0 | Game continues |
| `YOU_LOSE` | 1 | Player was caught |

---

## 4. How to Build and Run

### In CLion

1. Open the project folder in CLion (`File → Open`, select the folder containing `CMakeLists.txt`).
2. **Important:** Enable terminal emulation so `getch()` works correctly:
   - Click the run configuration dropdown (top right, next to the run button).
   - Select **Edit Configurations...**.
   - Under **CMake Application**, select the `project` target.
   - Check the box **"Emulate terminal in the output console"**.
3. Click the green **Run** button (or press `Shift+F10`).

### What you will see

The hardcoded 11×12 map is printed to the terminal. The player `P` starts at
position `(y=5, x=5)` and the Minotaur `M` starts at `(y=9, x=8)`.

The program then waits for a key press (`w`/`a`/`s`/`d` to move, `g` for debug).
Since player movement is not yet implemented in Week 1, only the map display
and the Minotaur's random movement will be visible in the game loop.

---

## 5. How to Run the Tests

The tests are in `tests.cpp` and use the **doctest** framework (included as
`doctest.h` — no extra installation needed).

### In CLion

1. In the run configuration dropdown, select the **tests** target (not `project`).
2. Click **Run**.
3. The output panel will show each test case with PASS or FAIL.

### Expected output (all tests passing)

```
[doctest] doctest version is "2.x.x"
[doctest] run with "--help" for options
===============================================================================
[doctest] test cases: 11 | 11 passed | 0 failed | 0 skipped
[doctest] assertions: 11 | 11 passed | 0 failed |
[doctest] Status: SUCCESS!
```

---

## 6. Test Cases Explained

### 6.1 `print_map` Smoke Test

**Test name:** `"print_map does not crash with a valid map"`

**Purpose:** `print_map()` returns `void` and prints to the terminal, so its
output cannot be checked programmatically. This test only verifies the function
completes without crashing or causing undefined behaviour.

**Setup:**
```cpp
char test_map[] = {
    WALL,   WALL,   WALL,
    WALL,   PLAYER, WALL,
    WALL,   WALL,   WALL
};
map = test_map;
width = 3;
height = 3;
```

This creates a minimal valid 3×3 map:
```
W W W
W P W
W W W
```

**Assertion:** `CHECK(true)` — if execution reaches this line, the function ran
successfully.

---

### 6.2 `check_win` Tests

All six tests set `width = 11` and `height = 12` to match the hardcoded map.

| # | Test name | Input `(y, x)` | Expected | Why |
|---|-----------|----------------|----------|-----|
| 1 | Player inside the map | `(5, 5)` | `KEEP_GOING` | Valid interior position |
| 2 | Player at top-left corner | `(0, 0)` | `KEEP_GOING` | Corner is still inside |
| 3 | Player below the map | `(12, 5)` | `YOU_WIN` | `y >= height` (12 >= 12) |
| 4 | Player above the map | `(-1, 5)` | `YOU_WIN` | `y < 0` |
| 5 | Player past right edge | `(5, 11)` | `YOU_WIN` | `x >= width` (11 >= 11) |
| 6 | Player past left edge | `(5, -1)` | `YOU_WIN` | `x < 0` |

Tests 3–6 each exercise one of the four branches in the `if` condition inside
`check_win()`, ensuring 100% branch coverage.

---

### 6.3 `check_loss` Tests

These tests do not require `map`, `width`, or `height` to be set because
`check_loss()` only compares the four coordinate arguments.

| # | Test name | Player | Minotaur | Expected | Why |
|---|-----------|--------|----------|----------|-----|
| 1 | Completely different positions | `(5,5)` | `(9,8)` | `KEEP_GOING` | Both coordinates differ |
| 2 | Only y matches | `(5,5)` | `(5,8)` | `KEEP_GOING` | Same row, different column |
| 3 | Only x matches | `(5,5)` | `(9,5)` | `KEEP_GOING` | Same column, different row |
| 4 | Exact same tile | `(5,5)` | `(5,5)` | `YOU_LOSE` | Both coordinates identical |

Tests 1–3 verify that a partial coordinate match is not enough to trigger a loss.
Test 4 verifies the actual loss condition.

---

## 7. Key Concepts and Data Layout

### Global variables (defined in `apsc142project.c`, accessed via `extern`)

| Variable | Type | Meaning |
|----------|------|---------|
| `map` | `char *` | Pointer to the 1D map array |
| `width` | `int` | Number of columns in the map |
| `height` | `int` | Number of rows in the map |

These are the **only** global variables allowed. All other data must be passed
as function arguments or stored as local variables.

### Symbol definitions (`defines.h`)

```c
#define PLAYER  'P'
#define MINOTAUR 'M'
#define WALL    'W'
#define EMPTY   ' '
```

Always use these names in code — never use the literal characters directly.

### Map storage: 1D array used as 2D

```
map.txt stores:            map[] in memory stores:
W  W  W                    ['W','W','W','W','P','W','W','W','W']
W  P  W        -->
W  W  W                    Access (y=1, x=1): map[1 * 3 + 1] = map[4] = 'P'
```

---

## 8. Common Mistakes to Avoid

| Mistake | Correct approach |
|---------|-----------------|
| Using `map[y][x]` (2D syntax) | Use `map[y * width + x]` |
| Printing two spaces between symbols | Print one space only |
| Using `'\n'` inside `printc()` | Call `printf("\n")` separately after each row |
| Adding extra global variables | Only use `map`, `width`, `height` |
| Hardcoding `width = 11` or `height = 12` inside functions | Always read from the global `width` and `height` |
| Printing win/loss messages outside the check functions | Messages are printed inside `check_win()` and `check_loss()` |
