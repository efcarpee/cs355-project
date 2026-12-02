
#include <stdio.h>
#include "snake.h"

// Draw the board and wait for a key before exiting.
int main(void) {
    initscr();
    noecho();
    cbreak();

    if (LINES < BOARD_ROWS + 2 || COLS < BOARD_COLS + 2) {
        endwin();
        fprintf(stderr, "Resize the terminal to at least 22 rows and columns.\n");
        return 1;
    }

    for (int row = 0; row < BOARD_ROWS + 2; row++) {
        for (int col = 0; col < BOARD_COLS + 2; col++) {
            if (row == 0 || row == BOARD_ROWS + 1 ||
                col == 0 || col == BOARD_COLS + 1) {
                mvaddch(row, col, '#');
            }
        }
    }

    refresh();
    getch();
    endwin();
    return 0;
}

// Author: Jason and Francois
// Deamo 

