#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"

// Jason and Francois - Initialize the game interface.
//Function prototype declaration 
int keyboard_input(Snake *snake);
void draw_board(void);
void draw_snake(const Snake *snake, int colors);
void draw_food(Position food, int colors);
void draw_status(const Snake *snake);
void draw_result(GameStatus status, const Snake *snake);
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
    
    // Francois - Set up colors when the terminal supports them.
    int colors = 0;
    if (has_colors() && start_color() != ERR && COLOR_PAIRS >= 4) {
        if (init_pair(1, COLOR_CYAN, COLOR_BLACK) != ERR &&
            init_pair(2, COLOR_GREEN, COLOR_BLACK) != ERR &&
            init_pair(3, COLOR_RED, COLOR_BLACK) != ERR) {
            colors = 1;
        }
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

        // Francois - Draw, read input and update the game.
        while (status == PLAYING) {
            erase();
            if (colors) attron(COLOR_PAIR(1));
            draw_board();
            if (colors) attroff(COLOR_PAIR(1));
            draw_snake(&snake, colors);
            draw_food(food, colors);
            draw_status(&snake);
            refresh();

            napms(150);
            if (!keyboard_input(&snake)) {
                break;
            }
            status = move_snake(&snake, &food);
        }

        if (status == PLAYING) {
            break;
        }

        // Francois - Show the result and wait for restart or quit.
                draw_result(status, &snake);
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

        // Francois - Draw the border around the playing area.
        void draw_board(void) {
            for (int row = 0; row < BOARD_ROWS + 2; row++) {
                for (int col = 0; col < BOARD_COLS + 2; col++) {
                    if (row == 0 || row == BOARD_ROWS + 1 ||
                        col == 0 || col == BOARD_COLS + 1) {
                        mvaddch(row, col, '#');
                    }
                }
            }
        }

        // Francois - Draw the snake using its current coordinates.
        void draw_snake(const Snake *snake, int colors) {
            if (colors) attron(COLOR_PAIR(2));
            for (int i = 0; i < snake->length; i++) {
                int row = snake->body[i].row;
                int col = snake->body[i].col;
                mvaddch(row + 1, col + 1, (i == 0) ? 'O' : 'o');
            }
            if (colors) attroff(COLOR_PAIR(2));
        }

        // Francois - Draw food at its current location.
        void draw_food(Position food, int colors) {
            if (colors) attron(COLOR_PAIR(3));
            mvaddch(food.row + 1, food.col + 1, '*');
            if (colors) attroff(COLOR_PAIR(3));
        }

        // Francois - Display the score, length and controls.
        void draw_status(const Snake *snake) {
            mvprintw(BOARD_ROWS + 2, 0, "Score: %d", snake->length - INITIAL_LENGTH);
            mvprintw(BOARD_ROWS + 3, 0, "Length: %d/%d", snake->length, WIN_LENGTH);
            mvprintw(BOARD_ROWS + 4, 0, "Arrow keys | q: quit");
        }

        // Francois - Display the final result of the game.
        void draw_result(GameStatus status, const Snake *snake) {
            erase();
            if (status == WON) {
                mvprintw(0, 0, "YOU WIN!");
            } else {
                mvprintw(0, 0, "GAME OVER!");
            }
            mvprintw(2, 0, "Final score: %d", snake->length - INITIAL_LENGTH);
            mvprintw(3, 0, "Final length: %d", snake->length);
            mvprintw(5, 0, "r: restart | q: quit");
            refresh();
        }

        // Francois - Handle keyboard input and change direction.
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
