// Author: Jason Gomes
//Test Snake
#include <stdio.h>
#include <stdlib.h>
#include "snake.h"


int main (void) {

  Snake snake;

Position food;

initialize_snake(&snake);

if(snake.length == INITIAL_LENGTH &&
  snake.direction == RIGHT) {

   printf("initialize passed\n");

}else {
     printf("initialize failed\n");

}

  
  change_direction(&snake, LEFT);

      if (snake.direction == RIGHT) {
   
    printf("Direction test passed\n");

        }else {
     printf("Direction test failed\n");
        }


generate_food(&snake, &food);

    if(food.row >= 0 && food.row < BOARD_ROWS &&
      food.col >= 0 && food.col < BOARD_COLS) {

      printf("food generation passed\n");

    } else {
      
      printf("food generation failed\n");

    }

    food.row=0;
    food.col=0;


        
    int old_col= snake.body[0].col;
    move_snake(&snake, &food);


        if (snake.body[0].col == old_col +1) {

      printf("Movement passed\n");
    } else{
    printf("movement failed\n");

    }

    food.row = snake.body[0].row;
    food.col = snake.body[0].col +1;

          move_snake(&snake, &food);
        
    if (snake.length == INITIAL_LENGTH +1) { 
      
      printf( "Growth passed\n");
  } else {
      printf("Growth failed\n");

  }

  snake.body[0].col = BOARD_COLS -1;
   
    if (move_snake(&snake, &food) == LOST) {
        printf("Wall collision passed\n");
    } else {
        printf("Wall collision failed\n");
    }

    return 0;
}
      
    