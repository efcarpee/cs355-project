/*
 * pacman.c
 *
 *  Pac-Man logic.
 */

#include <stdio.h>
#include <stdlib.h>

#define ROWS 30
#define COLS 30
#define NUM_GHOSTS 4
#define NUM_DOTS 150
#define NUM_PELLETS 4

// Structure used to store coordinates
typedef struct {
    int row;
    int col;
} Position;

// Structure used to store the player's information
typedef struct {
    Position position;
    int score;
    int powered;
    int alive;
} Player;

// Initialize the player at the top left corner
void initialize_player(Player *player) {
    player->position.row = 0;
    player->position.col = 0;
    player->score = 0;
    player->powered = 0;
    player->alive = 1;
}

// Move the player within the game boundaries
void move_player(Player *player, int row, int col) {
    int new_row = player->position.row + row;
    int new_col = player->position.col + col;

    if (new_row >= 0 && new_row < ROWS &&
        new_col >= 0 && new_col < COLS) {

        player->position.row = new_row;
        player->position.col = new_col;
    }
}