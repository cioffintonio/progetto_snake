# Terminal Snake Game in C

A classic arcade Snake game developed entirely in **C** for Windows, playable directly inside the terminal. This project features a complete Game Loop architecture, non-blocking input handling, and progressive difficulty scaling.

## ✨ Features

- **Fluid Movement:** Real-time input handling using `W`, `A`, `S`, `D` keys without requiring the Enter key.
- **Dynamic Difficulty:** The game speed increases progressively each time a specific score threshold is reached.
- **Anti-Suicide Algorithm:** The system rejects sudden 180° direction changes that would cause accidental self-collisions.
- **Safe Food Generation:** Food is randomly generated with a collision check system to prevent it from spawning on top of the snake's body.

## 🛠️ Technologies Used

- C Programming Language (ISO C99 standard or later)
- Windows-specific libraries (`<windows.h>`, `<conio.h>`) for time delays and non-blocking keyboard input handling.
- CMake build system

## 🚀 How to Run the Game

1. Clone the repository or download the source code file.
2. Open the project in an IDE (CLion is recommended) or compile it via Windows terminal using GCC:
   ```bash
   cmake . && cmake --build .
   ```
3. Run the generated `progetto_snake.exe` file inside your command prompt.

## 🎮 Game Controls

| Key | Action |
|-----|--------|
| **W** | Move UP |
| **A** | Move LEFT |
| **S** | Move DOWN |
| **D** | Move RIGHT |
| **X** | Exit Game |

## 📚 Code Structure Explanation

### Global Variables

```c
int x, y;                    // Head position coordinates
enum Direction dir;          // Current movement direction
int food_x, food_y;         // Food position coordinates
int score;                  // Current game score
int tail_x[], tail_y[];     // Arrays storing tail segment positions
int tail_length;            // Number of tail segments
int sleep_var;              // Speed control (milliseconds between frames)
int speed_incr;             // Threshold for speed increase
```

### Main Functions

#### `void setup()`
**Purpose:** Initializes the game state before the main loop starts.

**What it does:**
- Seeds the random number generator with current system time
- Sets snake head to center of grid
- Initializes direction to STOPPED (snake doesn't move until user input)
- Sets score to 0 and tail length to 0
- Generates first food position randomly
- Sets initial game speed

#### `void draw()`
**Purpose:** Renders the game board to the terminal each frame.

**What it does:**
- Clears the terminal screen
- Draws top and bottom borders with `#`
- Draws left and right borders with `#`
- For each grid position:
  - Prints `0` if it's the snake head
  - Prints `*` if it's the food
  - Prints `o` if it's a tail segment
  - Prints space otherwise
- Displays current score below the grid

#### `void input()`
**Purpose:** Handles real-time keyboard input without requiring Enter key press.

**What it does:**
- Uses `kbhit()` to check if a key was pressed
- Uses `getch()` to read which key was pressed
- Updates direction based on `W`, `A`, `S`, `D` keys
- **Anti-suicide logic:** Prevents turning 180° (UP↔DOWN, LEFT↔RIGHT) unless tail is empty
- `X` key exits the game

**Why the anti-suicide check?**
```c
if (dir != DOWN || tail_length == 0)
    dir = UP;
```
If snake is moving DOWN and you press W (UP), this would make it eat itself immediately. The check allows this only if `tail_length == 0` (first move of game).

#### `void logic()`
**Purpose:** Updates game state each frame (movement, collision detection, food eating).

**What it does:**

1. **Tail Movement:**
   - Shifts each tail segment to the position of the segment in front of it
   - Places head at index 0 of tail arrays
   - This creates the illusion of the snake moving forward

2. **Head Movement:**
   - Moves head one position in the current direction (UP/DOWN/LEFT/RIGHT)

3. **Boundary Collision Detection:**
   - Checks if head is outside grid boundaries
   - Sets `game_over = true` if collision detected

4. **Self-Collision Detection:**
   - Loops through all tail segments
   - Checks if head position matches any tail segment
   - Sets `game_over = true` if collision detected

5. **Food Eating:**
   - Checks if head position matches food position
   - If yes:
     - Increases score by 10 points
     - Checks if score milestone reached (50, 100, 150, etc.)
     - If yes, increases speed by decreasing `sleep_var` by 5ms
     - Generates new food position ensuring it doesn't spawn on snake
     - Adds new tail segment

6. **Safe Food Generation:**
   ```c
   do {
       // Generate random position
       food_x = rand() % WIDTH;
       food_y = rand() % HEIGHT;
       
       // Check if position is free
       if (food_x == x && food_y == y)
           food_on_tail = true;
       
       for (int i = 0; i < tail_length; i++) {
           if (food_x == tail_x[i] && food_y == tail_y[i])
               food_on_tail = true;
       }
   } while (food_on_tail);
   ```
   - Keeps generating random positions until finding one not occupied by snake

## 🔄 Game Loop Explanation

The main loop (lines 36-41) repeats continuously:

```c
while (!game_over) {
    draw();      // Render current game state
    input();     // Check for keyboard input
    logic();     // Update game logic
    Sleep(sleep_var);  // Pause (prevents snake moving too fast)
}
```

**Frame timing:**
- Game runs at ~10 FPS initially (100ms delay)
- Increases to ~12.5 FPS at score 50 (80ms)
- Increases to ~14.3 FPS at score 100 (70ms)
- Maximum speed: ~20 FPS (50ms minimum)

## 🎓 Learning Concepts Used

This project demonstrates several important C programming concepts:

| Concept | Where Used | Why Important |
|---------|-----------|---------------|
| **Enums** | `enum Direction` | Type-safe way to represent fixed options |
| **Arrays** | `tail_x[]`, `tail_y[]` | Storing multiple data points efficiently |
| **Global Variables** | `x`, `y`, `score`, etc. | Accessible across all functions |
| **Functions** | `setup()`, `draw()`, etc. | Organizing code into logical blocks |
| **Loops** | `while`, `for` | Iterating and repeating actions |
| **Conditionals** | `if`, `switch` | Making decisions in code |
| **Random Numbers** | `srand()`, `rand()` | Unpredictable food placement |
| **Windows API** | `Sleep()`, `kbhit()`, `getch()` | Platform-specific functionality |

## 📖 Variable Naming Guide

- **x, y**: Snake head coordinates (column, row)
- **dir**: Current direction snake is moving
- **food_x, food_y**: Food coordinates
- **tail_x[], tail_y[]**: Arrays of all tail segment coordinates
- **tail_length**: Number of tail segments (grows when eating food)
- **score**: Points accumulated (10 per food eaten)
- **sleep_var**: Milliseconds to pause each frame (lower = faster)
- **speed_incr**: Score threshold for next speed increase
- **printed_tail**: Flag to track if tail segment was drawn at position

## 🏆 How to Extend This Project

Once you're more comfortable with C, consider:

1. **Add High Score System** - Save best score to a file
2. **Add Pause Function** - Press `P` to pause/resume
3. **Add Difficulty Modes** - Easy/Medium/Hard starting speeds
4. **Add Obstacles** - Walls that block movement
5. **Improve Graphics** - Use colors or Unicode characters
6. **Sound Effects** - Play sounds when eating food (requires Windows audio API)

## 📝 Credits & Collaboration

This project was developed as a hands-on learning experience in C programming and logic design, optimized through a collaborative code review and refactoring process with the AI Gemini.

## 📚 Additional Documentation

For a complete step-by-step explanation of every part of the code, see **COMPLETE_DOCUMENTATION.md** in this repository.

