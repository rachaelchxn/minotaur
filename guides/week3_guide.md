# Week 3 Guide — Load the Map and Reveal Vision

**Course:** APSC 142 – Introduction to Programming for Engineers II  
**Lab Week:** 11  
**Goal:** Replace hardcoded setup with file-based map loading, locate the characters automatically, reveal only the player's local vision, and safely support escape-by-leaving-the-map.

---

## Table of Contents

1. [What Was Done This Week](#1-what-was-done-this-week)
2. [Files Changed](#2-files-changed)
3. [Function Details](#3-function-details)
   - [print_revealed_map()](#31-print_revealed_map)
   - [locate_character()](#32-locate_character)
   - [load_map()](#33-load_map)
   - [main() integration](#34-main-integration)
   - [move_character() boundary safety update](#35-move_character-boundary-safety-update)
4. [How to Build and Run](#4-how-to-build-and-run)
5. [How to Run the Tests](#5-how-to-run-the-tests)
6. [Test Cases Explained](#6-test-cases-explained)
   - [load_map tests](#61-load_map-tests)
   - [locate_character tests](#62-locate_character-tests)
   - [print_revealed_map smoke test](#63-print_revealed_map-smoke-test)
   - [escape boundary safety tests](#64-escape-boundary-safety-tests)
7. [Key Concepts](#7-key-concepts)
8. [Known Build Note on Windows/MSVC](#8-known-build-note-on-windowsmsvc)
9. [Common Mistakes to Avoid](#9-common-mistakes-to-avoid)

---

## 1. What Was Done This Week

This week completed the required Week 3 map-loading and visibility work:

| Function / Area | File | Status |
|-----------------|------|--------|
| `print_revealed_map()` | `map.c` | Implemented |
| `locate_character()` | `map.c` | Implemented |
| `load_map()` | `map.c` | Implemented |
| `main()` file-based setup | `apsc142project.c` | Implemented |
| Player escape boundary safety | `character.c` | Implemented |
| Week 3 tests | `tests.cpp` | Added / Updated |

After this week:

- The game loads the map from `map.txt` instead of using a hardcoded array.
- The player and Minotaur positions are found automatically by scanning the loaded map.
- The default map display is now the local revealed view around the player.
- Missing map / missing player / missing Minotaur are handled with the required return codes.
- Dynamically allocated map memory is released before program exit.
- The player can safely escape through a boundary opening without causing out-of-bounds memory access.

This week intentionally does **not** add unrelated features such as a debug full-map toggle key.

---

## 2. Files Changed

### `map.c`
- Implemented `print_revealed_map()`.
- Implemented `locate_character()`.
- Implemented `load_map()` using dynamic allocation and variable map dimensions.
- Added small internal helper logic for symbol validation and capacity growth.

### `apsc142project.c`
- Replaced hardcoded map setup with `load_map(MAP_NAME, &height, &width)`.
- Replaced hardcoded player / Minotaur coordinates with `locate_character()`.
- Returned `ERR_NO_MAP`, `ERR_NO_PLAYER`, or `ERR_NO_MINOTAUR` when setup fails.
- Changed the default display from full-map printing to `print_revealed_map()`.
- Freed the loaded map before exiting.

### `character.c`
- Updated `move_character()` so that stepping outside the map is only allowed for the player.
- Prevented out-of-bounds array access when a move would leave the map.
- Kept the Minotaur blocked from moving outside the map.

### `tests.cpp`
- Added tests for successful map loading.
- Added tests for load failure.
- Added tests for `locate_character()` found / not found behaviour.
- Added a smoke test ensuring `print_revealed_map()` does not mutate the map.
- Added tests for the player escape path and Minotaur boundary blocking.

No unrelated gameplay features were added.

---

## 3. Function Details

### 3.1 `print_revealed_map()`

**Location:** `map.c`  
**Prototype:** `void print_revealed_map(int player_y, int player_x);`

**What it does:**  
Prints a map with the same overall dimensions as the full map, but only reveals tiles within `PLAYER_VISION_DISTANCE` of the player. Tiles outside the visible square are printed as empty spaces.

**Important detail:**  
This function only changes what is printed. It does **not** modify the underlying `map` array.

**How it works:**

```
For every tile (y, x) in the map:
    if abs(y - player_y) <= PLAYER_VISION_DISTANCE
       and abs(x - player_x) <= PLAYER_VISION_DISTANCE
        print the real map tile
    else
        print EMPTY
```

Because both row distance and column distance are checked, the visible region is a square centered on the player, including diagonals.

**Example with `PLAYER_VISION_DISTANCE = 2`:**

If the player is at `(5, 5)`, then rows `3..7` and columns `3..7` are visible.

---

### 3.2 `locate_character()`

**Location:** `map.c`  
**Prototype:** `int locate_character(char character, int *character_y, int *character_x);`

**What it does:**  
Searches the global 1D map array for a requested character, typically `PLAYER` or `MINOTAUR`.

If found:
- writes the coordinates into the output pointers
- returns `FOUND_CHARACTER`

If not found:
- leaves the caller's coordinates unchanged
- returns `CHARACTER_NOT_FOUND`

**How it works:**

```
For y = 0 to height - 1:
    For x = 0 to width - 1:
        if map[y * width + x] == character:
            write y and x
            return FOUND_CHARACTER
return CHARACTER_NOT_FOUND
```

This function depends on the same 1D indexing layout used throughout the project:

```
index = y * width + x
```

---

### 3.3 `load_map()`

**Location:** `map.c`  
**Prototype:** `char *load_map(char *filename, int *map_height, int *map_width);`

**What it does:**  
Reads a map file, dynamically allocates a flat array for the map, stores the symbols in 1D row-major order, and returns the loaded map pointer.

**Behaviour on success:**
- returns a dynamically allocated `char *`
- sets `*map_height`
- sets `*map_width`

**Behaviour on error:**
- returns `NULL`
- does not modify `*map_height` or `*map_width`

**How it works conceptually:**

1. Open the map file.
2. Read it one character at a time.
3. Build each input line dynamically.
4. For each completed line, read the map symbols at positions `0, 3, 6, ...`
   because the map format uses symbols separated by two spaces.
5. Append those symbols into a dynamically growing 1D map buffer.
6. Record width from the first non-empty row.
7. Ensure every later row has the same width.
8. Return the allocated map.

**Why positions `0, 3, 6, ...`?**

A row such as

```
W  P     M
```

is stored in the file as alternating map symbols plus two separator spaces. That means each tile begins 3 characters after the previous one.

**Minimal defensive behaviour included:**
- returns `NULL` if the file cannot be opened
- returns `NULL` if allocation fails
- returns `NULL` if an invalid symbol is encountered
- returns `NULL` if rows are inconsistent widths
- ignores `\r` so Windows line endings work correctly

This is intentionally a small, practical level of validation rather than an over-engineered parser.

---

### 3.4 `main()` integration

**Location:** `apsc142project.c`  
**Prototype:** `int main(void);`

**What changed this week:**

The game no longer starts from a hardcoded map array and hardcoded coordinates.

It now performs setup in this order:

```
1. map = load_map(MAP_NAME, &height, &width)
   if NULL -> return ERR_NO_MAP

2. locate_character(PLAYER, ...)
   if missing -> free(map), return ERR_NO_PLAYER

3. locate_character(MINOTAUR, ...)
   if missing -> free(map), return ERR_NO_MINOTAUR

4. enter the game loop
   - print_revealed_map(...)
   - read input
   - update Minotaur
   - check loss
   - move player
   - check win
   - check loss again

5. free(map) before returning
```

**Why check loss before and after player movement?**
- Before player movement: the Minotaur may have just caught the player.
- After player movement: the player may move onto the Minotaur or remain in a losing state after the turn update.

**Why `print_revealed_map()` instead of `print_map()`?**  
Week 3 requires the default display to show only the player's local visible area.

---

### 3.5 `move_character()` boundary safety update

**Location:** `character.c`  
**Prototype:** `int move_character(int *y, int *x, char direction, char character);`

**Problem that had to be fixed:**  
The Week 2 movement logic directly accessed:

```
map[new_y * width + new_x]
```

If the player tried to move outside the map through a broken boundary opening, `new_y` or `new_x` could become invalid, causing an out-of-bounds access before `check_win()` had a chance to report victory.

**Week 3 solution used:**

- If the new coordinates are outside the map **and the moving character is the player**:
  - erase the old player position from the map
  - update the player's coordinates to the out-of-bounds location
  - return `MOVED_OKAY`
- If the new coordinates are outside the map **and the moving character is not the player**:
  - return `MOVED_WALL`
  - do not update the map or coordinates

**Why this works correctly:**
- The player can leave the map safely.
- `check_win()` still remains the function that decides whether the game is won.
- The Minotaur does not gain permission to go out of bounds.

---

## 4. How to Build and Run

### In CLion

1. Open the project folder.
2. For the `project` target, enable **Emulate terminal in the output console** so `getch()` behaves correctly.
3. Run the `project` target.

### What you should observe now

- The map is loaded from `map.txt`.
- The initial view is partially hidden based on player vision.
- The player and Minotaur start where they are placed in the map file.
- If the player escapes the map boundaries, the win message is printed.
- If required setup data is missing, the program returns the appropriate error code.

---

## 5. How to Run the Tests

The automated tests are in `tests.cpp` and use `doctest.h`.

### Recommended test target
- Run the `tests` executable / target, not the main game executable.

### What the Week 3 tests cover
- file loading success
- file loading failure
- character location success
- character location failure
- revealed-map smoke behaviour
- safe player escape outside the map
- Minotaur boundary restriction

---

## 6. Test Cases Explained

### 6.1 `load_map` Tests

**Test: valid rectangular file loads successfully**
- writes a temporary map file
- calls `load_map()`
- checks returned pointer is not `NULL`
- checks width and height are correct
- checks the loaded 1D map contents exactly match the expected symbols

**Test: missing file returns `NULL`**
- calls `load_map()` with a filename that does not exist
- verifies the return value is `NULL`
- verifies the output width / height variables are unchanged

---

### 6.2 `locate_character` Tests

**Found case:**
- builds a small in-memory test map
- verifies `PLAYER` is found at the correct `(y, x)`
- verifies `MINOTAUR` is found at the correct `(y, x)`

**Not found case:**
- builds a map without a Minotaur
- verifies `CHARACTER_NOT_FOUND` is returned
- verifies the output coordinates are unchanged

---

### 6.3 `print_revealed_map` Smoke Test

Because `print_revealed_map()` prints directly to the console, the current test keeps the check minimal:

- call `print_revealed_map()` on a valid map
- verify it does not crash
- verify the underlying map array is unchanged after printing

This is enough to prove the function behaves as a view operation rather than mutating game state.

---

### 6.4 Escape Boundary Safety Tests

**Player escape test:**
- place the player on the left edge
- move left
- verify `move_character()` returns `MOVED_OKAY`
- verify the player's coordinate becomes outside the map (`x == -1`)
- verify `check_win()` then returns `YOU_WIN`

**Minotaur boundary test:**
- place the Minotaur on the left edge
- attempt to move left
- verify `move_character()` returns `MOVED_WALL`
- verify coordinates do not change
- verify the map still contains the Minotaur at the original location

---

## 7. Key Concepts

### Dynamic memory ownership
`load_map()` allocates memory, so the caller becomes responsible for freeing it. In this project, `main()` must call `free(map)` before returning after successful load.

### Row-major 1D map storage
Even though the map is visually 2D, it is stored in one flat array:

```
index = y * width + x
```

This is used consistently by:
- `print_map()`
- `print_revealed_map()`
- `locate_character()`
- `move_character()`
- `sees_player()`
- `charge_minotaur()`

### Visibility is presentation, not state
`print_revealed_map()` changes only what the player sees, not what the game logic stores.

### Escaping the map is a coordinate state
The player wins not by standing on a special tile, but by moving to coordinates outside the valid map bounds. That is why boundary-safe movement and `check_win()` must work together.

---

## 8. Known Build Note on Windows/MSVC

If you build with MSVC on Windows, the current `CMakeLists.txt` may fail because it includes GCC/Clang-style flags such as:

- `-Wno-format`
- `-Wno-unused-parameter`
- `-Werror=vla`

These are not valid MSVC command-line options.

That build issue is separate from the Week 3 gameplay implementation itself. The code changes in this week were made without expanding project scope into broader build-system redesign.

---

## 9. Common Mistakes to Avoid

1. **Do not assume the map is always 11×12.**  
   `load_map()` must work for other rectangular sizes too.

2. **Do not overwrite `map_height` / `map_width` when loading fails.**  
   On error, return `NULL` and leave the caller's output values unchanged.

3. **Do not modify the real map inside `print_revealed_map()`.**  
   It is only a printing function.

4. **Do not hardcode player or Minotaur coordinates in `main()`.**  
   Use `locate_character()`.

5. **Do not forget to free the loaded map.**  
   The map comes from dynamic allocation.

6. **Do not allow the Minotaur to leave the map.**  
   Only the player may move out of bounds for the escape win condition.

7. **Do not add unrelated Week 4+ features here.**  
   Week 3 should stay focused on map loading, locating, revealed display, and safe escape handling.
