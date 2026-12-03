#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"

// Jason and Francois - Initialize the game interface.
int main(void) {
    initscr();
    noecho();
    cbreak();
    curs_set(0);

    if (LINES < BOARD_ROWS + 2 || COLS < BOARD_COLS + 2) {
        endwin();
        fprintf(stderr, "Resize the terminal to at least 22 rows and columns.\n");
        return 1;
    }

    // Francois - Initialize the snake and food.
    Snake snake;
    Position food;

    srand(time(NULL));
    initialize_snake(&snake);

    if (!generate_food(&snake, &food)) {
        endwin();
        return 1;
    }

    // Draw the board.
    for (int row = 0; row < BOARD_ROWS + 2; row++) {
        for (int col = 0; col < BOARD_COLS + 2; col++) {
            if (row == 0 || row == BOARD_ROWS + 1 ||
                col == 0 || col == BOARD_COLS + 1) {
                mvaddch(row, col, '#');
            }
        }
    }

    // Francois - Draw the snake.
    for (int i = 0; i < snake.length; i++) {
        int row = snake.body[i].row;
        int col = snake.body[i].col;

        if (i == 0) {
            mvaddch(row + 1, col + 1, 'O');
        } else {
            mvaddch(row + 1, col + 1, 'o');
        }
    }

    // Francois - Draw the food.
    mvaddch(food.row + 1, food.col + 1, '*');

    refresh();
    getch();
    endwin();

    return 0;
}