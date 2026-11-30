# Snake

A terminal-based Snake game written in C using the ncurses library for the CS 355 Systems Programming final project. The game is designed to run in a Linux terminal through GitHub Codespaces.

## Game Description

The player controls a snake that moves around a bounded playing area. The objective is to collect randomly generated food while avoiding collisions with the walls and the snake's own body. Each time the snake consumes food, its length increases by one character.

## Game Requirements

- A playing area of at least 20x20 characters with a visible border.
- An initial snake length of three characters.
- Continuous movement at a predefined speed.
- Randomly generated food.
- Keyboard controls to change the snake's direction.
- The player wins when the snake reaches half the perimeter of the border.
- The player loses when the snake collides with a wall or itself.

## Responsibilities

**Game Logic**

- Snake data structures and initialization
- Snake movement
- Random food generation
- Snake growth
- Collision detection
- Win and loss conditions

**Interface**

- ncurses initialization and rendering
- Playing area and border
- Keyboard controls
- Game speed and timing
- Win and loss screens

**Responsibilities**

- Integration of game logic and interface
- Testing and debugging
- Final demonstration

## Project Structure

- `snake.c` — Implementation of the game logic.
- `snake.h` — Shared constants, data structures, and function prototypes.

## Development

Both team members work on the main branch of the shared GitHub repository. Each member is responsible for their assigned functionality, documenting their code, and maintaining a consistent commit history throughout development.

## Technologies

- C
- Git and GitHub
- GitHub Codespaces

## Project Status

Currently in development.