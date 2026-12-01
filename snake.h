#ifndef SNAKE_H
#define SNAKE_H

#define BOARD_ROWS 20
#define BOARD_COLS 20
#define INITIAL_LENGTH 3
#define MAX_LENGTH (BOARD_ROWS * BOARD_COLS)
#define WIN_LENGTH (BOARD_ROWS + BOARD_COLS + 2)

// Possible movement directions
typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

// store coordinates
typedef struct {
    int row;
    int col;
} Position;

// store snake information
typedef struct {
    Position body[MAX_LENGTH];  // body[0] is the head
    int length;                 // Current length
    Direction direction;        // Current direction
} Snake;

// Possible results of a game update
typedef enum {
    PLAYING,
    WON,
    LOST
} GameStatus;

// Function prototypes
void initialize_snake(Snake *snake);
void change_direction(Snake *snake, Direction direction);
int generate_food(const Snake *snake, Position *food);
GameStatus move_snake(Snake *snake, Position *food);

#endif
