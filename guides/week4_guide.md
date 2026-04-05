# Week 4 Guide — Debug View and Charge Catch Handling

**Course:** APSC 142 – Introduction to Programming for Engineers II  
**Lab Week:** 12  
**Goal:** Add a temporary full-map debug view while keeping the normal revealed display, and make the Minotaur stop charging immediately once it catches the player.

---

## Table of Contents

1. [What Was Done This Week](#1-what-was-done-this-week)
2. [Files Changed](#2-files-changed)
3. [Function Details](#3-function-details)
   - [main debug mode integration](#31-main-debug-mode-integration)
   - [charge_minotaur catch-stop update](#32-charge_minotaur-catch-stop-update)
4. [How to Build and Run](#4-how-to-build-and-run)
5. [How to Run the Tests](#5-how-to-run-the-tests)
6. [Test Cases Explained](#6-test-cases-explained)
   - [charge_minotaur catch tests](#61-charge_minotaur-catch-tests)
   - [main debug mode test](#62-main-debug-mode-test)
7. [Key Concepts](#7-key-concepts)
8. [Common Mistakes to Avoid](#8-common-mistakes-to-avoid)

---

## 1. What Was Done This Week

This week added two focused gameplay improvements:

| Function / Area | File | Status |
|-----------------|------|--------|
| `main()` debug input | `apsc142project.c` | Implemented |
| `charge_minotaur()` catch-stop logic | `character.c` | Updated |
| Week 4 tests | `tests.cpp` | Added / Updated |

After this week:

- The normal game view is still the revealed local map from Week 3.
- Pressing `g` shows the full map once for debugging.
- Pressing `g` does **not** consume a turn.
- The Minotaur now stops charging as soon as it lands on the player's tile.
- Tests cover both the new debug behaviour and the updated charge behaviour.

This week is intentionally small in scope. It does not replace the Week 3 revealed display, and it does not redesign the game loop beyond the required debug input handling.

---

## 2. Files Changed

### `apsc142project.c`
- Added a check for input `g` after `getch()` reads the user's key.
- Calls `print_map()` to reveal the full map for debugging.
- Uses `continue` so the turn ends immediately after printing the debug view.
- Keeps the normal default display as `print_revealed_map()`.

### `character.c`
- Updated `charge_minotaur()` so that after each charge step, it checks whether the Minotaur has reached the player.
- Returns immediately when the player is caught, instead of continuing to the second step.
- Preserves the existing wall-destruction behaviour from Week 2.

### `tests.cpp`
- Added a test where `charge_minotaur()` catches the player on the first step.
- Added a test where `charge_minotaur()` catches the player on the second step.
- Added a main-loop test verifying that debug input reveals the full map without advancing the turn.

No unrelated gameplay systems were changed.

---

## 3. Function Details

### 3.1 `main()` debug mode integration

**Location:** `apsc142project.c`  
**Prototype:** `int main(void);`

**What it does:**  
Keeps the normal Week 3 behaviour of printing the revealed map each turn, but adds a special debug key. If the user presses `g`, the program prints the full map and then restarts the loop without updating the Minotaur or moving the player.

**How it works conceptually:**

```
Start each loop:
    print_revealed_map(player_y, player_x)
    input = getch()

    if input is EOF / Ctrl-D:
        stop the loop

    if input == 'g':
        print_map()
        continue

    update_minotaur(...)
    check_loss(...)
    move_character(...)
    check_win(...)
    check_loss(...)
```

**Why `continue` is the important part:**  
The debug view is meant to be informational only. It should not count as a player move, should not cause the Minotaur to move, and should not change the map state. Using `continue` exits the current turn immediately after `print_map()`.

**Why this fits the Week 3 design:**  
Week 3 changed the default display to `print_revealed_map()`. Week 4 keeps that default and adds a temporary override for debugging, rather than undoing the visibility system.

---

### 3.2 `charge_minotaur()` catch-stop update

**Location:** `character.c`  
**Prototype:** `int charge_minotaur(int *y, int *x, int player_y, int player_x, char charge_direction);`

**What changed this week:**  
Week 2 already made the Minotaur charge two tiles and stop if it hit a wall. Week 4 adds one more required stopping condition: if the Minotaur catches the player during step 1 or step 2, the charge must end immediately.

**How it works now:**

```
1. Validate direction
   else -> return MOVED_INVALID_DIRECTION

2. Repeat MINOTAUR_CHARGE_STEP_SIZE times:
      a. Compute new_y, new_x
      b. Remember whether the destination is a WALL
      c. Erase old Minotaur position
      d. Move Minotaur into the new tile
      e. Update *y and *x
      f. If new position == player position -> return MOVED_OKAY
      g. If destination was a WALL      -> return MOVED_WALL

3. If both steps finish normally -> return MOVED_OKAY
```

**Why this order matters:**  
The catch check must happen after each individual step, not only after the whole 2-step charge finishes. Otherwise the Minotaur could move onto the player and then continue one more tile, which would be incorrect.

**What stayed the same from Week 2:**
- Invalid directions still return `MOVED_INVALID_DIRECTION`.
- A wall still gets destroyed when the Minotaur charges into it.
- If no wall is hit and no player is caught, the Minotaur still completes the full two-tile charge.

**Example: catching on the first step**

```
Before charging RIGHT:      After step 1:
. M P .                     . . M .
  ^   ^                         ^
  M   Player                    Minotaur stops here immediately
```

The Minotaur should stop on the player's tile instead of moving one extra tile.

---

## 4. How to Build and Run

### In CLion

1. Open the project folder.
2. For the `project` target, enable **Emulate terminal in the output console** so `getch()` works correctly.
3. Run the `project` target.

### What you should observe now

- The game still starts by showing the revealed local view around the player.
- If you press `g`, the full map is printed immediately.
- After showing the full map, no turn is consumed.
- On the next normal input, gameplay continues as before.
- If the Minotaur reaches the player during the first step of a charge, it stops immediately instead of continuing past the player.
- If the Minotaur reaches the player during the second step, it also stops there immediately.

---

## 5. How to Run the Tests

The automated tests are in `tests.cpp` and use `doctest.h`.

### Recommended test target
- Run the `tests` executable / target, not the main game executable.

### What the Week 4 tests add
- first-step charge catch behaviour
- second-step charge catch behaviour
- debug input inside `main()` without consuming a turn

All earlier tests from Weeks 1–3 should still pass, so Week 4 acts as a small extension rather than a replacement of previous functionality.

---

## 6. Test Cases Explained

### 6.1 `charge_minotaur` Catch Tests

**Test: catches player on the first step**
- places the Minotaur one tile away from the player
- charges toward the player
- verifies the Minotaur stops on the player's tile after step 1
- verifies the old tile becomes `EMPTY`
- verifies the next tile beyond the player is unchanged

This test proves the function does **not** continue to step 2 after a catch on step 1.

**Test: catches player on the second step**
- places the player two tiles away from the Minotaur in the charge direction
- charges toward the player
- verifies the Minotaur moves through the intermediate tile
- verifies the Minotaur stops on the player's tile after step 2
- verifies it does not move any farther

This test proves the same stopping logic works regardless of which step performs the catch.

---

### 6.2 `main` Debug Mode Test

**Test: debug input reveals the full map without advancing the turn**
- writes a temporary map file
- scripts keyboard input as `g`, then end-of-input
- runs `main()` through the test wrapper
- verifies `main()` returns `NO_ERROR`
- verifies the final freed map snapshot matches the original expected map layout

**Why the snapshot check is useful:**  
If pressing `g` accidentally advanced the turn, then the Minotaur might move or the map might change before `free(map)` is called. Matching the original map proves the debug key behaved as a view-only action.

---

## 7. Key Concepts

### Debug view is presentation, not gameplay
`print_map()` in Week 4 is used as a temporary inspection tool. It does not replace `print_revealed_map()` as the normal display, and it should not change whose turn it is.

### Multi-step movement needs step-by-step checks
`charge_minotaur()` is not one big teleport. It is a sequence of two smaller moves. Because of that, important events such as catching the player or hitting a wall must be checked after each step.

### How Week 4 connects to earlier weeks
- **Week 1** introduced `print_map()`, so Week 4 now reuses that older full-map view as a debug feature.
- **Week 2** introduced `charge_minotaur()`, and Week 4 refines that same mechanic by adding a correct stopping condition on capture.
- **Week 3** made `print_revealed_map()` the default display, and Week 4 preserves that design while adding a temporary override key for debugging.

This makes Week 4 feel like a small integration week: it combines existing pieces instead of introducing a completely new subsystem.

---

## 8. Common Mistakes to Avoid

1. **Do not make `g` consume a normal turn.**  
   If `update_minotaur()` or player movement still happens after `g`, the debug key is implemented incorrectly.

2. **Do not replace the Week 3 default display with `print_map()`.**  
   The normal gameplay view should remain `print_revealed_map()`.

3. **Do not wait until after the full charge loop to check for a catch.**  
   The catch must stop the charge immediately after the step that reaches the player.

4. **Do not break the Week 2 wall behaviour while adding the Week 4 catch logic.**  
   Hitting a wall must still destroy that wall and stop the charge.

5. **Do not treat debug mode as a stateful new game mode.**  
   In this project it is only a one-input temporary full-map print.
