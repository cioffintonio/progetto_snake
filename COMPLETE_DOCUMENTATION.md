# Complete Documentation - Terminal Snake Game

*Comprehensive guide explaining every aspect of the project in detail*

## 📋 Table of Contents

1. [Introduction](#introduction)
2. [Program Structure](#program-structure)
3. [Global Variables Explanation](#global-variables-explanation)
4. [Detailed Function Explanation](#detailed-function-explanation)
5. [The Game Loop](#the-game-loop)
6. [Important Algorithms](#important-algorithms)
7. [Concepts Learned](#concepts-learned)
8. [How to Try Modifications](#how-to-try-modifications)

---

## Introduction

This Snake game is a didactic project designed to teach:
- How to organize a program into functions
- How to manage game state (variables)
- How to create a game loop (game loop)
- How to handle input and output
- How to implement collision logic

**IMPORTANT:** You are a beginner, so don't worry if everything seems complex at first. This is normal! Read this documentation step by step.

---

## Program Structure

### Main Files

```
progetto_snake/
├── main.c                 # All C code
├── CMakeLists.txt        # Build configuration
└── README.md             # Basic documentation
```

### General Code Schema

```
┌─────────────────────────┐
│     main()              │ ← Program starting point
├─────────────────────────┤
│    setup()              │ ← Initialize game
│    while (!game_over) { │ ← Main loop
│      draw()             │ ← Draw screen
│      input()            │ ← Read key presses
│      logic()            │ ← Update game state
│      Sleep()            │ ← Pause to control speed
│    }                    │
└─────────────────────────┘
```

---

## Global Variables Explanation

### What are global variables?

A **global variable** is a variable declared outside any function and can be used by ALL functions in the program.

```c
int x = 5;  // Global - accessible everywhere

void my_function() {
    printf("%d", x);  // I can use x here
}
```

In our project we use many global variables (which we'll learn to organize better in the future):

### Snake Head Coordinates

```c
int x;  // Horizontal coordinate (column, 0-19)
int y;  // Vertical coordinate (row, 0-19)
```

**Visual example of grid:**
```
y=0: #  0 1 2 3 4  ...
y=1: # ... FOOD ... #
y=2: #    SNAKE    #
...
     x=0 x=1 x=2 ...
```

If snake is at center: `x = 10, y = 10`

### Movement Direction

```c
enum Direction {STOPPED, LEFT, RIGHT, UP, DOWN};
enum Direction dir;
```

An **enum** is a type that can only contain specific values.

**Possible values:**
- `STOPPED` = 0 (snake stationary at start)
- `LEFT` = 1 (move left)
- `RIGHT` = 2 (move right)
- `UP` = 3 (move up)
- `DOWN` = 4 (move down)

### Food

```c
int food_x;    // Food X coordinate
int food_y;    // Food Y coordinate
```

Food appears randomly at a grid position.

### Score

```c
int score;     // Total score (starts at 0, +10 per food)
```

Increases by 10 points each time snake eats food.

### Snake Tail (The Most Complex Part!)

```c
int tail_x[WIDTH * HEIGHT];     // Array of X coordinates
int tail_y[HEIGHT * WIDTH];     // Array of Y coordinates
int tail_length;                // Number of segments
```

**What do they mean?**

An **array** is a list of values of the same type:

```c
int numbers[5] = {10, 20, 30, 40, 50};
         ↓
      index 0, 1, 2, 3, 4
```

In our case:
```c
tail_x[0] = 10;  // First tail segment has x=10
tail_x[1] = 11;  // Second segment has x=11
tail_x[2] = 12;  // Etc.
```

**How does the tail work?**

When the snake moves:

```
Initial position:
Head: (10, 10)
Tail: segment0(9,10), segment1(8,10), segment2(7,10)

↓ After 1 movement right:

Head: (11, 10)
Tail: segment0(10,10), segment1(9,10), segment2(8,10)
      ↑ It became the first segment of the head
```

Each segment takes the position of the segment in front of it. It's like a train where each car follows the one ahead!

### Game Speed

```c
int sleep_var;      // Milliseconds pause between frames
int speed_incr;     // Score threshold for speed increase
```

**How it works:**

```
Start: sleep_var = 100ms (1 movement every 100ms = ~10 FPS)

Score reaches 50:
  speed_incr = 100
  sleep_var = 95ms (faster!)

Score reaches 100:
  speed_incr = 150
  sleep_var = 90ms (even faster!)

Minimum: sleep_var = 40ms (maximum speed)
```

---

## Detailed Function Explanation

### 1. `void setup()`

**What it does:** Prepares the game BEFORE it starts

**Code analyzed line by line:**

```c
void setup() {
    // Line 47: Initialize random number generator
    srand(time(NULL));
    // time(NULL) = number of seconds since 1970
    // This number always changes, so rand() generates different numbers each time
    
    // Line 48: Game is not over
    game_over = false;
    
    // Lines 49-50: Position snake at center of grid
    x = WIDTH / 2;      // 20 / 2 = 10
    y = HEIGHT / 2;     // 20 / 2 = 10
    
    // Line 51: Snake doesn't move until user presses a key
    dir = STOPPED;
    
    // Line 52: Start with 0 points
    score = 0;
    
    // Line 53: At start you don't have a tail yet
    tail_length = 0;
    
    // Lines 54-55: Food appears at random position
    food_x = rand() % WIDTH;   // Random number from 0 to 19
    food_y = rand() % HEIGHT;
    
    // Line 56: First speed increase happens at 50 points
    speed_incr = 50;
    
    // Line 57: Initially game is slow (100ms)
    sleep_var = 100;
}
```

### 2. `void draw()`

**What it does:** Draws the game on screen every frame

**The process:**

```c
// Clear screen
printf("\033[H\033[J");

// Draw top border
for (int i = 0; i < WIDTH + 2; i++) printf("#");

// For each row of grid
for (int i = 0; i < HEIGHT; i++) {
    printf("#");  // Left border
    
    for (int j = 0; j < WIDTH; j++) {
        // If this cell is snake head
        if (i == y && j == x)
            printf("0");  // Print 0
        
        // Otherwise if it's food
        else if (i == food_y && j == food_x)
            printf("*");  // Print *
        
        // Otherwise check if it's part of tail
        else {
            bool printed_tail = false;
            for (int k = 0; k < tail_length; k++) {
                if (tail_x[k] == j && tail_y[k] == i) {
                    printf("o");  // Print o for tail
                    printed_tail = true;
                    break;  // No need to check other segments
                }
            }
            // If not tail, print empty space
            if (!printed_tail)
                printf(" ");
        }
    }
    
    printf("#\n");  // Right border + new line
}

// Bottom border
for (int i = 0; i < WIDTH + 2; i++) printf("#");

// Show score
printf("\nScore: %d\n", score);
```

**Example output:**

```
######################
#  *                 #
#                    #
#         0          #
#                    #
#                    #
######################
Score: 0
```

### 3. `void input()`

**What it does:** Reads key presses without waiting for Enter

**How it works:**

```c
void input() {
    // kbhit() returns true if a key was pressed
    if (kbhit()) {
        // getch() reads which key was pressed
        switch (getch()) {
            case 'w':  // If user presses W
                // You can turn up ONLY if you weren't going down
                // (unless it's the first move)
                if (dir != DOWN || tail_length == 0)
                    dir = UP;
                break;
            case 's':  // If user presses S
                if (dir != UP || tail_length == 0)
                    dir = DOWN;
                break;
            case 'd':  // If user presses D
                if (dir != LEFT || tail_length == 0)
                    dir = RIGHT;
                break;
            case 'a':  // If user presses A
                if (dir != RIGHT || tail_length == 0)
                    dir = LEFT;
                break;
            case 'x':  // If user presses X
                game_over = true;  // End game
                break;
        }
    }
}
```

**Why the anti-suicide check?**

If snake is moving RIGHT and you press A (LEFT), then snake will turn and eat its head!

```
Before:  → →  (going right)
Then:    ← ↑  (press left) CRASH!
```

So the code says: "You can go left ONLY if you were already going left OR right (and if you don't have a tail yet)".

```c
if (dir != LEFT || tail_length == 0)
    dir = RIGHT;
```

Translated: "You can turn RIGHT if you're NOT going LEFT, or if tail is 0"

### 4. `void logic()`

**What it does:** Updates game logic each frame (movement, collision detection, food eating)

#### Part 1: Tail Movement

```c
// Move each segment to position of segment in front of it
for (int i = tail_length - 1; i > 0; i--) {
    tail_x[i] = tail_x[i - 1];  // Segment i takes position of i-1
    tail_y[i] = tail_y[i - 1];
}

// First segment goes where head was
if (tail_length > 0) {
    tail_x[0] = x;
    tail_y[0] = y;
}
```

**Visual of process:**

```
Before:
Head: (5, 5)
Tail[0]: (4, 5)
Tail[1]: (3, 5)
Tail[2]: (2, 5)

After backward loop (from i=2 to i=1):
Tail[2] = Tail[1] = (3, 5)
Tail[1] = Tail[0] = (4, 5)

After assigning Tail[0]:
Tail[0] = (5, 5)  ← Old head position

Result:
Head: (5, 5)
Tail[0]: (5, 5)
Tail[1]: (4, 5)  ← Slides back
Tail[2]: (3, 5)  ← Slides back
```

#### Part 2: Head Movement

```c
switch (dir) {
    case UP:
        y--;  // Move up 1 row (y decreases)
        break;
    case DOWN:
        y++;  // Move down 1 row (y increases)
        break;
    case RIGHT:
        x++;  // Move right (x increases)
        break;
    case LEFT:
        x--;  // Move left (x decreases)
        break;
}
```

#### Part 3: Wall Collision Check

```c
if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
    game_over = true;
```

If head goes outside grid boundaries (20x20), game ends.

#### Part 4: Self-Collision Check

```c
for (int i = 0; i < tail_length; i++) {
    if (tail_x[i] == x && tail_y[i] == y) {
        game_over = true;  // Head touched a tail segment
    }
}
```

#### Part 5: Eating Food (The Tricky Part!)

```c
if (x == food_x && y == food_y) {
    // Head touched food!
    
    score += 10;  // +10 points
    
    // Check if it's time to increase speed
    if (score == speed_incr && sleep_var > 40) {
        speed_incr += 50;    // Next increase at score 100 (or 150, 200...)
        sleep_var -= 5;      // Make game 5ms faster
    }
    
    // Generate new food - but where snake isn't!
    bool food_on_tail;
    do {
        food_on_tail = false;
        food_x = rand() % WIDTH;
        food_y = rand() % HEIGHT;
        
        // Check if food is on head
        if (food_x == x && food_y == y) {
            food_on_tail = true;  // Regenerate
        }
        
        // Check if food is on any tail segment
        for (int i = 0; i < tail_length; i++) {
            if (food_x == tail_x[i] && food_y == tail_y[i]) {
                food_on_tail = true;  // Regenerate
                break;  // No need to check rest
            }
        }
    } while (food_on_tail);  // Repeat until valid position found
    
    // Add new tail segment
    tail_x[tail_length] = x;
    tail_y[tail_length] = y;
    tail_length++;  // Increase tail length by 1
}
```

**The `do...while` loop explained:**

```c
do {
    // Code that executes at least once
} while (condition);  // If true, repeat
```

In our case:
```
Generate random position
If it's occupied, food_on_tail = true
If food_on_tail is true, generate again
Until you find a free position
```

---

## The Game Loop

### How the main loop works

```c
int main(void) {
    setup();  // Initialize only once
    
    while (!game_over) {  // Repeat until game_over is false
        draw();           // 1. Draw screen
        input();          // 2. Read input
        logic();          // 3. Update logic
        Sleep(sleep_var); // 4. Wait (controls speed)
    }
    
    printf("\n Game Over!\n");
    return 0;
}
```

### Timeline Visualization

```
Frame 0: draw() → input() → logic() → Sleep(100ms)
Frame 1: draw() → input() → logic() → Sleep(100ms)
Frame 2: draw() → input() → logic() → Sleep(100ms)
...
When game_over becomes true, loop stops
```

### Frame Rate (FPS)

```
sleep_var = 100ms → ~10 FPS
sleep_var = 80ms  → ~12.5 FPS
sleep_var = 50ms  → ~20 FPS
sleep_var = 40ms  → ~25 FPS
```

**FPS = Frames Per Second = How many times per second the game updates**

---

## Important Algorithms

### 1. Anti-Suicide Algorithm

**Problem:** If snake goes RIGHT and you press A (LEFT), it dies immediately.

**Solution:** Don't allow 180-degree turns.

```c
if (dir != DOWN || tail_length == 0)
    dir = UP;
```

**Interpretation:**
- If current direction is NOT DOWN → Allow UP ✓
- OR if tail_length is 0 (first move) → Allow anyway ✓
- Otherwise → Don't allow ✗

### 2. Safe Food Generation

**Problem:** Food could appear on top of snake.

**Solution:** Check all snake positions before placing food.

```c
do {
    // Generate random position
    food_x = rand() % WIDTH;
    food_y = rand() % HEIGHT;
    
    // Check if it's free
    food_on_tail = false;
    
    if (food_x == x && food_y == y)  // On head?
        food_on_tail = true;
    
    for (int i = 0; i < tail_length; i++) {  // On tail?
        if (food_x == tail_x[i] && food_y == tail_y[i])
            food_on_tail = true;
    }
} while (food_on_tail);  // If occupied, generate again
```

### 3. Dynamic Difficulty

**Problem:** Game becomes boring if it stays same speed forever.

**Solution:** Increase speed at score milestones.

```c
if (score == speed_incr && sleep_var > 40) {
    speed_incr += 50;    // Next milestone: 50 points ahead
    sleep_var -= 5;      // Reduce delay by 5ms
}
```

---

## Concepts Learned

### Basic Programming Concepts

| Concept | Explanation | Where Used |
|---------|------------|-----------|
| **Variables** | Containers of data that change over time | `x`, `y`, `score` |
| **Arrays** | List of values of same type | `tail_x[]`, `tail_y[]` |
| **Enums** | Type that can only have certain values | `enum Direction` |
| **Functions** | Reusable blocks of code | `setup()`, `draw()` |
| **While Loop** | Repeat code while condition is true | Game loop |
| **For Loop** | Repeat code N times | Drawing grid |
| **If Conditional** | Execute code only if condition is true | Collisions |
| **Switch** | Choose action based on value | Game input |

### Advanced Concepts

| Concept | Explanation | Where Used |
|---------|------------|-----------|
| **Game Loop** | Infinite cycle that continuously updates game | `main()` |
| **State Management** | Variables representing game state | `game_over`, `x`, `y` |
| **Collision Detection** | Detect collisions between objects | Walls, tail, food |
| **Random Generation** | Generate random numbers | Food position |
| **Non-blocking Input** | Read input without waiting | `kbhit()` |
| **Time-based Logic** | Update logic with time delay | `Sleep()` |

---

## How to Try Modifications

As a beginner? Try these experiments in the code!

### Experiment 1: Change Grid Size

```c
#define WIDTH 30   // Change from 20 to 30
#define HEIGHT 30  // Change from 20 to 30
```

**Effect:** Grid becomes larger, game lasts longer.

### Experiment 2: Change Initial Speed

```c
sleep_var = 50;  // Change from 100 to 50 - start faster!
```

**Effect:** Snake moves twice as fast.

### Experiment 3: Change Speed Increases

```c
speed_incr = 30;  // Change from 50 - increase more frequently
sleep_var = 95;   // Change from 100
```

**Effect:** Game becomes harder faster.

### Experiment 4: Change Points Per Food

```c
score += 20;  // Change from 10 to 20
```

**Effect:** Reach speed milestones more quickly.

### Experiment 5: Change Snake Character

```c
printf("X");  // Change '0' from '0' to 'X' for head
printf("@");  // Change 'o' from 'o' to '@' for tail
```

**Effect:** Snake looks different.

### Experiment 6: Disable Anti-Suicide

Temporarily remove check in input():

```c
if (dir != DOWN || tail_length == 0)
    dir = UP;

// Change to:
if (true)  // Always true = no check
    dir = UP;
```

**Effect:** You can turn 180° and die instantly! (To understand why check is needed)

---

## Current Limitations and Future Learning

These are reasons why the code might seem "messy" or "inefficient". They're NOT mistakes! They're learning opportunities:

### Problem: Too Many Global Variables
```c
int x, y, food_x, food_y, score, ...
```
**Reason:** Easy to understand for beginners.
**Future Solution:** Learn `struct` to group related variables.

### Problem: Single File
```
main.c (everything here)
```
**Reason:** Simplicity for small projects.
**Future Solution:** Learn to separate into `.h` (header) and `.c` (source).

### Problem: Windows Only
```c
#include <windows.h>
#include <conio.h>
```
**Reason:** Simple for local use.
**Future Solution:** Learn preprocessor directives for cross-platform code.

### Problem: No Input Validation
```c
switch (getch()) {
    // What happens if you press Q? Nothing!
}
```
**Reason:** Limited input is easier to handle.
**Future Solution:** Learn error handling.

---

## Conclusion

Congratulations! You've created a working game that demonstrates important programming concepts.

**Your next steps:**
1. Completely understand the code (use this documentation!)
2. Try the experiments to see how things change
3. Make small modifications and see what happens
4. Add simple features (e.g., display high score)
5. Learn other C concepts and apply them here

**Remember:** Programming is learned by doing. Experiment, make mistakes, learn. Don't be afraid! 🎮
