/*
 * snake.c - Implementation of the Snake game logic.
 */

#include "snake.h"
#include <stdlib.h>


// Author: Jason Gomes
// Initialize the snake in the center of the board.
void initialize_snake(Snake *snake) {
    snake->length = INITIAL_LENGTH;
    snake->direction = RIGHT;

    for (int i = 0; i < snake->length; i++) {
        snake->body[i].row = BOARD_ROWS / 2;
        snake->body[i].col = BOARD_COLS / 2 - i;
    }
}

//Change direction without allowing a direct reversal.
void change_direction(Snake *snake, Direction direction) {
    if ((snake->direction == UP && direction == DOWN) ||
        (snake->direction == DOWN && direction == UP) ||
        (snake->direction == LEFT && direction == RIGHT) ||
        (snake->direction == RIGHT && direction == LEFT)) {
        return;
    }
    snake->direction = direction;
}

// Author: Jason Gomes
//Check whether a position overlaps the snake's body.
static int on_snake(const Snake *snake, Position position, int segments) {
    for (int i = 0; i < segments; i++) {
        if (snake->body[i].row == position.row &&
            snake->body[i].col == position.col) {
            return 1;
        }
    }
    return 0;
}

// Author: Jason Gomes
// Place food on a randomly chosen empty cell.
int generate_food(const Snake *snake, Position *food) {
    if (snake->length >= MAX_LENGTH) {
        return 0;
    }

    do {
        food->row = rand() % BOARD_ROWS;
        food->col = rand() % BOARD_COLS;
    } while (on_snake(snake, *food, snake->length));

    return 1;
}

// Author: Jason Gomes
// Advance one step, check collisions, and grow if needed.
GameStatus move_snake(Snake *snake, Position *food) {
    Position next = snake->body[0];

    switch (snake->direction) {
        case UP:    next.row--; break;
        case DOWN:  next.row++; break;
        case LEFT:  next.col--; break;
        case RIGHT: next.col++; break;
    }

    // Check whether the next position is outside the playing area.
    if (next.row < 0 || next.row >= BOARD_ROWS ||
        next.col < 0 || next.col >= BOARD_COLS) {
        return LOST;
    }

    int eating = (next.row == food->row && next.col == food->col);

    // The tail moves away unless the snake is growing.
    int segments = snake->length;
    if (!eating) {
        segments--;
    }
    if (on_snake(snake, next, segments)) {
        return LOST;
    }

    if (eating) {
        if (snake->length >= MAX_LENGTH) {
            return WON;
        }
        snake->length++;
    }

    // Shift the body backwards before updating the head.
    for (int i = snake->length - 1; i > 0; i--) {
        snake->body[i] = snake->body[i - 1];
    }
    snake->body[0] = next;

    if (snake->length >= WIN_LENGTH) {
        return WON;
    }

    if (eating) {
        generate_food(snake, food);
    }
    return PLAYING;
}
