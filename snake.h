#ifndef SNAKE_H
#define SNAKE_H

#define ROWS 20
#define COLS 20
#define INITIAL_LENGTH 3
#define MAX_LENGTH (ROWS * COLS)

// Possible movement directions
typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

// Structure used to store coordinates
typedef struct {
    int row;
    int col;
} Position;

// Structure used to store snake information
typedef struct {
    Position body[MAX_LENGTH];  // body[0] is the head
    int length;                 // Current length
    Direction direction;        // Current direction
} Snake;

// Function prototypes
void initialize_snake(Snake *snake);

#endif