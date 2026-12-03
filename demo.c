#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"

// Jason and Francois - Initialize the game interface.

//Function prototype 
int keyboard_input(Snake *snake);
// Jason and Francois - Initialize and run the game.
int main(void) {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(0);

    if (LINES < BOARD_ROWS + 4 || COLS < BOARD_COLS + 2) {
        endwin();
        fprintf(stderr, "Resize the terminal to at least 24 rows and 22 columns.\n");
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

    GameStatus status = PLAYING;

    // Francois - Main game loop.
    while (status == PLAYING) {

        clear();

        // Francois - Draw the board.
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

        mvprintw(BOARD_ROWS + 2, 0, "Arrow keys | q: quit");

        refresh();

        // Francois - Control the movement speed.
        napms(150);

        // Read keyboard input.
        if (keyboard_input(&snake) == 0) {
            break;
        }

        // Update the snake's position and game status.
        status = move_snake(&snake, &food);
    }

    endwin();
    return 0;
}
// Francois - Handle keyboard input and change the snake's direction.
int keyboard_input(Snake *snake) {
    int ch = getch();

    switch (ch) {
        case KEY_UP:
            change_direction(snake, UP);
            break;

        case KEY_DOWN:
            change_direction(snake, DOWN);
            break;

        case KEY_LEFT:
            change_direction(snake, LEFT);
            break;

        case KEY_RIGHT:
            change_direction(snake, RIGHT);
            break;

        case 'q':
            return 0;

        default:
            break;
    }

    return 1;
}