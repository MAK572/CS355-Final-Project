/*
 * Author: Marcus Kabel
 * Course: CS355 - Systems Programming
 * Project: Snake Game
 * File: game.c
 *
 * Purpose:
 * Implements the core mechanics of the Snake game,
 * including snake movement, random food generation,
 * collision detection, growth, scoring, and win/loss
 * conditions.
 */

 // Include the libraries required for the game.
#include <stdio.h>     // Standard input and output
#include <stdlib.h>    // Random number generation
#include <time.h>      // Time functions
#include "game.h"      // Shared variables and functions

/*
 * Purpose: Define arrays that store the horizontal
 * and vertical coordinates of each snake segment.
 *
 * Index 0 represents the head of the snake.
 */

int snakeX[MAX_LENGTH];    // Horizontal coordinates
int snakeY[MAX_LENGTH];    // Vertical coordinates

// Define starting lenght and movement
int snakeLength = 3; // Starting length
int direction = RIGHT; // Starting Driection

// Store food coordinates
int foodX;      // Horizontal food coordinates
int foodY;      // Vertical food coordinates

// Define variables that will track the score and game status
int score = 0;      // Starting score
int gameOver = 0;   // Game has not ended
int gameWon = 0;    // Player has not won
int quitGame = 0;   // Player has not quit

// Store previous position of the tail

static int oldTailX;
static int oldTailY;

// Store last movement direction, prevents snake from reversing on itself

static int lastDirection = RIGHT;

// Track the number of food items consumed, determines score multiplier
static int foodEaten = 0;

/*
 * Author: Marcus Kabel
 * Function: initializeGame()
 *
 * Purpose:
 * Initializes the starting state of the game.
 * Places the snake in the center of the playing area,
 * resets the game variables, and generates the first
 * food item.
 */

 void initializeGame(void) {

    snakeLength = 3;    // Reset snake to starting length

    direction = RIGHT;  // Set starting direction

    lastDirection = RIGHT; // Reset previous movement direction

    score = 0;          // Reset player score

    foodEaten = 0;      // Reset the number of food items consumed

    //Reset all game status variables
    gameOver = 0;
    gameWon = 0;
    quitGame = 0;

    // Position the snake in the center

    for (int i = 0; i < snakeLength; i++) {

        snakeX[i] = WIDTH / 2 - i; // Position each segment horizontally

        snakeY[i] = HEIGHT / 2; // Position each segment vertically
    }

    // Initialize Random number generator

    srand(time(NULL));

    // Generate the first food
    generateFood();
 }

 /*
 * Author: Marcus Kabel
 * Function: generateFood()
 * Purpose:
 * Generates food at a random location inside the
 * playing area. Prevents food from appearing on
 * any segment of the snake.
 */

 void generateFood(void) {

    int validPosition; // Tracks whether position is valid

    /*
     * Author: Marcus Kabel
     * Purpose: Continue generating random coordinates
     * until an unoccupied position is found.
     */

     do {

        validPosition = 1; // Assume the selected position is valid

        //Generate random coordinates
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;

        /*
 * Author: Marcus Kabel
 * Purpose: Increase the difficulty of food placement
 * as the player consumes more food.
 */

int edgeChance = 0;

// Determine difficulty based on food consumed
if (foodEaten >= 30) {
    edgeChance = 75;
}
else if (foodEaten >= 20) {
    edgeChance = 50;
}
else if (foodEaten >= 10) {
    edgeChance = 25;
}

/*
 * Author: Marcus Kabel
 * Purpose: Randomly place food along one of the
 * four edges based on the current difficulty.
 */

if (rand() % 100 < edgeChance) {

    // Randomly select one of the four edges
    int edge = rand() % 4;

    switch (edge) {

        case 0:
            foodY = 0;          // Top edge
            break;

        case 1:
            foodY = HEIGHT - 1; // Bottom edge
            break;

        case 2:
            foodX = 0;          // Left edge
            break;

        case 3:
            foodX = WIDTH - 1;  // Right edge
            break;
    }
}

        /*
         * Author: Marcus Kabel
         * Purpose: Check every snake segment to make
         * sure food does not appear inside the snake.
         */

         for (int i = 0; i < snakeLength; i++) {

            // Check if both coordinates match
            if (foodX == snakeX[i] &&
                foodY == snakeY[i]) {

                // Mark position as invalid
                validPosition = 0;

                // Stops checking
                break;
               }
         }

     } while (validPosition == 0);

 }

 /*
 * Author: Marcus Kabel
 * Function: changeDirection()
 *
 * Purpose:
 * Changes the movement direction of the snake.
 * Prevents the snake from moving directly backward
 * into its own body.
 */

 void changeDirection(int newDirection) {

    // Prevent invalid direction values
    if (newDirection < UP || newDirection > RIGHT) {
        return;
 }
    // Prevent reversing (up to down)
    if (lastDirection == UP && newDirection == DOWN) {
        return;
    }

    // Prevent reversing (down to up)
    if (lastDirection == DOWN && newDirection == UP) {
        return;
    }

    // Prevent reversing (left to right)
    if (lastDirection == LEFT && newDirection == RIGHT) {
        return;
    }


    // Prevent reversing (right to left)
    if (lastDirection == RIGHT && newDirection == LEFT) {
        return;
    }

    // Update snake direction
    direction = newDirection;
}

/*
 * Author: Marcus Kabel
 * Function: moveSnake()
 *
 * Purpose:
 * Moves the snake one position in its current direction.
 * Each body segment moves into the previous position
 * of the segment in front of it.
 */

 void moveSnake(void){

    // Save current tail position before moving, incase of growth

    oldTailX = snakeX[snakeLength - 1];
    oldTailY = snakeY[snakeLength - 1];

    // Move each body segment into previous position of the segment in front
     for (int i = snakeLength - 1; i > 0; i--) {

        snakeX[i] = snakeX[i - 1]; // Update horizontal position

        snakeY[i] = snakeY[i - 1]; // Update vertical position
    }

    // Move the head of the snake according to current direction

    switch (direction) {

        case UP:
            snakeY[0]--; // Move head upward
            break;

        case DOWN:
            snakeY[0]++; // Move head downward
            break;

        case LEFT:
            snakeX[0]--; // Move head left
            break;

        case RIGHT:
            snakeX[0]++; // Move head right
            break;
    }

    // Save the direction used for this movement
    lastDirection = direction;

 }

 /*
 * Author: Marcus Kabel
 * Function: checkWallCollision()
 *
 * Purpose:
 * Checks if the head of the snake has moved
 * outside the boundaries of the playing area.
 * Returns 1 if a collision occurs, otherwise 0.
 */

 int checkWallCollision(void) {

    // Check left and right boundaries
    if (snakeX[0] < 0 || snakeX[0] >= WIDTH) {
        return 1;
    }

    // Check top and bottom boundaries
    if (snakeY[0] < 0 || snakeY[0] >= HEIGHT) {
        return 1;
    }

    // No wall collision
    return 0;
}

/*
 * Author: Marcus Kabel
 * Function: checkSelfCollision()
 *
 * Purpose:
 * Checks whether the head of the snake has collided
 * with any of its own body segments.
 * Returns 1 if a collision occurs, otherwise 0.
 */

 int checkSelfCollision(void) {

    // Compare the head with each body segment
    for (int i = 1; i < snakeLength; i++) {

        // Check if both coordinates match
        if (snakeX[0] == snakeX[i] &&
            snakeY[0] == snakeY[i]) {

            // Self collision detected
            return 1;
        }
    }

    // No self collision
    return 0;
}

/*
 * Author: Marcus Kabel
 * Function: checkFoodCollision()
 *
 * Purpose:
 * Checks whether the head of the snake has reached
 * the current location of the food.
 * Returns 1 if food is consumed, otherwise 0.
 */


int checkFoodCollision(void) {

    // Compare the head coordinates with the food coordinates
    if (snakeX[0] == foodX &&
        snakeY[0] == foodY) {

        // Food has been consumed
        return 1;
    }

    // Food has not been consumed
    return 0;
}

/*
 * Author: Marcus Kabel
 * Function: growSnake()
 *
 * Purpose:
 * Increases the length of the snake by one segment
 * Increases the player's score when food is consumed.
 */

 void growSnake(void) {

    // Prevents the snake from exceeding its maximum length
    if (snakeLength >= MAX_LENGTH) {
        return;
    }

    // Add a new segment at the previous tail position
    snakeX[snakeLength] = oldTailX;
    snakeY[snakeLength] = oldTailY;

    // Increase the length of the snake
    snakeLength++;

    /*
    * Author: Marcus Kabel
     * Purpose: Increase the score multiplier every
    * five food items consumed.
    */

    int multiplier = (foodEaten / 5) + 1;

    // Increase the player's score
    score += multiplier;

    // Increase the number of food items consumed
    foodEaten++;

    /*
     * Author: Marcus Kabel
    * Purpose: Provide a 10 percent chance of earning
    * five additional bonus points when consuming food.
    */

    if (rand() % 10 == 0) {

    // Award five additional bonus points
    score += 5;
}

}

/*
 * Author: Marcus Kabel
 * Function: checkWin()
 *
 * Purpose:
 * Determines whether the snake has reached the
 * required length to win the game.
 * Updates the game status if the player wins.
 */

 void checkWin(void) {

    // Check if the snake has reached the length to win
    if (snakeLength >= WIN_LENGTH) {

        gameWon = 1;    // Player has won

        gameOver = 1;   // Game Over
    }
}

/*
 * Author: Marcus Kabel
 * Function: updateGame()
 *
 * Purpose:
 * Updates the game during each movement cycle.
 * Handles snake movement, collision detection,
 * food consumption, growth, and winning conditions.
 */

 void updateGame(void) {

    // Do not update if the game has ended or the player quit
    if (gameOver == 1 || quitGame == 1) {
        return;
    }

     // Move the snake in its current direction
    moveSnake();

    // Check if the snake has collided with the wall or its own body
     if (checkWallCollision() == 1 ||
        checkSelfCollision() == 1) {

        gameOver = 1;   // Game Over
        gameWon = 0;    // Player has lost

        return;
    }

      /*
     * Author: Marcus Kabel
     * Purpose: Check if the snake has consumed food.
     * Increase the snake's length and score, check
     * for a win, and generate new food if needed.
     */

    if (checkFoodCollision() == 1) {

         // Increase the snake's length and score
        growSnake();

        // Check if the player has won
        checkWin();

        // Generate new food if the game is still running
        if (gameOver == 0) {
            generateFood();
        }
    }
}