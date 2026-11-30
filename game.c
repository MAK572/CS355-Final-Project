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

    score = 0;          // Reset player score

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