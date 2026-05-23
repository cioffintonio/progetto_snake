#include <stdio.h>
#include <stdbool.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20 //length of my grid
#define HEIGHT 20 //height of my grid

bool game_over; //boolean variable for game over
enum Direction {STOPPED, LEFT, RIGHT, UP, DOWN}; //define an enumerated type for directions

int x; // global variable for x coordinate
int y; // global variable for y coordinate
enum Direction dir; // global variable for directions

int food_x;
int food_y; //global variables for food coordinates
int score; //global variable for game score

int tail_x[WIDTH * HEIGHT];
int tail_y[HEIGHT * WIDTH]; //arrays that will store the coordinates of the tail segments
int tail_length; //variable that counts the number of tail segments

int sleep_var; // variable that modifies the snake's speed
int speed_incr; //variable that modifies the snake's speed based on the score

void setup(); // coordinate setup function
void draw(); // grid creation function
void input(); //input function without interruption
void logic(); //function translating input into actual movements

int main(void) {
    setup(); //call setup function
    while (!game_over) { //the game continues until game over
        draw();
        input();
        logic();
        Sleep(sleep_var); //pause of tot milliseconds to prevent the snake from moving too fast
    }
    printf("\n Game Over!\n");
    return 0;
}

void setup() {
    srand(time(NULL)); //this way the rand function will shuffle values based on the computer clock
    game_over = false;
    x = WIDTH / 2;
    y = HEIGHT / 2; //set spatial coordinates to the center of the grid
    dir = STOPPED; //set direction to STOPPED to prevent the snake from moving at start
    score = 0; //initial score
    tail_length = 0; //initial tail is empty
    food_x = rand() % WIDTH;
    food_y = rand() % HEIGHT; //the food will appear for the first time at a random point inside the grid
    speed_incr = 50;
    sleep_var = 100;
}

void draw() {
    printf("\033[H\033[J"); //clear the terminal
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#"); // define top border
    }
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            if (i == y && j == x)
                printf("0"); //prints the snake's head
            else if (i == food_y && j == food_x)
                printf("*"); //prints the food
            else {
                bool printed_tail = false; //variable verifying if the tail was printed or not
                for (int k = 0; k < tail_length; k++) {
                    if (tail_x[k] == j && tail_y[k] == i) {
                        printf("o"); //prints the tail
                        printed_tail = true;
                        break;
                    }
                }
                if (!printed_tail)
                    printf(" "); //if the tail was not printed, print empty space
            }
        }
        printf("#");
        printf("\n"); //define side borders
    }
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#"); // define bottom border
    }
    printf("\nScore: %d\n", score);
}

void input() {
    if (kbhit()) { //function that returns true if the user presses a key at that instant
        switch (getch()) {
            //input function without confirmation
            case 'w':
                // you move UP only if you are not already going DOWN
                if (dir != DOWN || tail_length == 0)
                    dir = UP;
                break;
            case 's':
                // you move DOWN only if you are not already going UP
                if (dir != UP || tail_length == 0)
                    dir = DOWN;
                break;
            case 'd':
                // you move RIGHT only if you are not already going LEFT
                if (dir != LEFT || tail_length == 0)
                    dir = RIGHT;
                break;
            case 'a':
                // you move LEFT only if you are not already going RIGHT
                if (dir != RIGHT || tail_length == 0)
                    dir = LEFT;
                break;
            case 'x':
                game_over = true;
                break;
        }
    }
}

void logic() { //use a switch where I modify the coordinates according to the chosen direction
    for (int i = tail_length - 1; i > 0; i--) {
        tail_x[i] = tail_x[i - 1];
        tail_y[i] = tail_y[i - 1]; //tail segments will shift their coordinates to the previous segments
    }
    if (tail_length > 0) {
        tail_x[0] = x;
        tail_y[0] = y; //the first tail segment will take the current position of the head
    }
    switch (dir) {
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        case RIGHT:
            x++;
            break;
        case LEFT:
            x--;
            break;
    }
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        game_over = true; // the game ends if the snake touches the grid borders
    for (int i = 0; i < tail_length; i++) {
        if (tail_x[i] == x && tail_y[i] == y) {
            game_over = true; //the game ends if the snake touches itself (including the tail)
        }
    }
    if (x == food_x && y == food_y) {
        score += 10; //increment score by 10 when the snake eats the fruit
        if (score == speed_incr && sleep_var > 40) {
            speed_incr += 50;
            sleep_var -= 5; //increases the snake's speed when the score rises
        }
        bool food_on_tail;
        do {
            food_on_tail = false;
            food_x = rand() % WIDTH;
            food_y = rand() % HEIGHT;

            // check if it touches the head
            if (food_x == x && food_y == y) {
                food_on_tail = true;
            }

            // check if it touches any segment of the tail
            for (int i = 0; i < tail_length; i++) {
                if (food_x == tail_x[i] && food_y == tail_y[i]) {
                    food_on_tail = true;
                    break; // useless to check the rest of the tail, we must regenerate anyway
                }
            }
        } while (food_on_tail); // If it touches the head or the tail, regenerate from scratch
        tail_x[tail_length] = x;
        tail_y[tail_length] = y; //create the new segment under the head
        tail_length++; //increment tail by 1
    }
}