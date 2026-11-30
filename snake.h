#ifndef SNAKE_H
#define SNAKE_H

#define ROWS 20
#define COLS 20
#define MAX_LENGTH (ROWS * COLS)
#define INITIAL_LENGTH 3

// Structure used to store coordinates
typedef struct {
    int row;
    int col;
} Position;

// Structure used to store snake information
typedef struct {
    Position body[MAX_LENGTH];
    int length;
    int direction;
} Snake;

// Function prototypes
void initialize_snake(Snake *snake);

#endif