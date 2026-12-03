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

    if (LINES < BOARD_ROWS + 5 || COLS < BOARD_COLS + 2) {
        endwin();
        fprintf(stderr, "Resize the terminal to at least 25 rows and 22 columns.\n");
        return 1;
    }

    srand(time(NULL));

    // Francois - Allow the player to restart the game.
    while (1) {
        Snake snake;
        Position food;

        initialize_snake(&snake);

        if (!generate_food(&snake, &food)) {
            endwin();
            return 1;
        }

        GameStatus status = PLAYING;
        timeout(0);

        // Francois - Main game loop.
        while (status == PLAYING) {
            clear();

            // Draw the board.
            for (int row = 0; row < BOARD_ROWS + 2; row++) {
                for (int col = 0; col < BOARD_COLS + 2; col++) {
                    if (row == 0 || row == BOARD_ROWS + 1 ||
                        col == 0 || col == BOARD_COLS + 1) {
                        mvaddch(row, col, '#');
                    }
                }
            }

            // Draw the snake.
            for (int i = 0; i < snake.length; i++) {
                int row = snake.body[i].row;
                int col = snake.body[i].col;

                if (i == 0) {
                    mvaddch(row + 1, col + 1, 'O');
                } else {
                    mvaddch(row + 1, col + 1, 'o');
                }
            }

            // Draw the food.
            mvaddch(food.row + 1, food.col + 1, '*');

            // Francois - Display the score and current length.
            mvprintw(BOARD_ROWS + 2, 0, "Score: %d",
                     snake.length - INITIAL_LENGTH);

            mvprintw(BOARD_ROWS + 3, 0, "Length: %d/%d",
                     snake.length, WIN_LENGTH);

            mvprintw(BOARD_ROWS + 4, 0, "Arrow keys | q: quit");

            refresh();
            napms(150);

            if (keyboard_input(&snake) == 0) {
                break;
            }

            status = move_snake(&snake, &food);
        }

        // Exit if the player pressed q during the game.
        if (status == PLAYING) {
            break;
        }

        // Francois - Display the final game result.
        clear();

        if (status == WON) {
            mvprintw(0, 0, "YOU WIN!");
        } else if (status == LOST) {
            mvprintw(0, 0, "GAME OVER!");
        }

        mvprintw(2, 0, "Final score: %d",
                 snake.length - INITIAL_LENGTH);

        mvprintw(3, 0, "Final length: %d", snake.length);
        mvprintw(5, 0, "r: restart | q: quit");

        refresh();

        // Francois - Wait for the player to restart or quit.
        timeout(-1);
        flushinp();

        int choice;

        do {
            choice = getch();
        } while (choice != 'r' && choice != 'q');

        if (choice == 'q') {
            break;
        }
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