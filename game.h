/*
 * Author: Marcus Kabel
 * Course: CS355 - Systems Programming
 * Project: Snake Game
 * File: game.h
 *
 * Purpose:
 * Defines the shared constants, variables, and function
 * prototypes used throughout the Snake game. This header
 * allows the game logic and display files to work together.
 */

// Prevents header file from being included multiple times
#ifndef GAME_H
#define GAME_H

/*
 * Author: Marcus Kabel
 * Purpose: Define the dimensions of the playing area.
 */

 #define WIDTH 20
 #define HEIGHT 20

 /*
 * Author: Marcus Kabel
 * Purpose: Define the settings and limitations of the game.
 */


 #define MAX_LENGTH (WIDTH * HEIGHT) // Maximum snake
 #define WIN_LENGTH (WIDTH + HEIGHT + 2) // Length required to win
 #define GAME_SPEED 150                  // Movement delay in milliseconds

 /*
 * Author: Marcus Kabel
 * Purpose: Assign integer values to each movement direction.
 */

 #define UP 0 // Move Up
 #define DOWN 1 // Move Down
 #define LEFT 2 // Move Left
 #define RIGHT 3 // Move right

 /*
 * Author: Marcus Kabel
 * Purpose: Define WASD keyboard controls and the quit key.
 */

 #define KEY_W 'w'    // Move upward
 #define KEY_A 'a'    // Move left
 #define KEY_S 's'    // Move downward
 #define KEY_D 'd'    // Move right
 #define KEY_Q 'q'    // Quit the game

 /*
 * Author: Marcus Kabel
 * Purpose: Declare shared arrays that store the horizontal
 * and vertical coordinates of each snake segment.
 *
 * Index 0 represents the head of the snake.
 * The remaining indexes represent the body and tail.
 */

 extern int snakeX[MAX_LENGTH]; // Horizontal Coordinates
 extern int snakeY[MAX_LENGTH]; // Vertical Coordinates

 /*
 * Author: Marcus Kabel
 * Purpose: Declare variables that store information
 * about the current state of the snake.
 */

 extern int snakeLength; // Current snake length
 extern int direction;   // Current movement direction

 /*
 * Author: Marcus Kabel
 * Purpose: Declare variables that store the coordinates
 * of the randomly generated food.
 */

 extern int foodX; // Horizontal food coordinate
 extern int foodY; // Vertical food coordinate

 /*
 * Author: Marcus Kabel
 * Purpose: Declare variables that track the current
 * status and progress of the game.
 *
 * Status variables use 0 for false and 1 for true.
 */

extern int score;       // Total points earned
extern int gameOver;    // Indicates whether the game has ended
extern int gameWon;     // Indicates whether the player has won
extern int quitGame;    // Indicates whether the player has quit

/*
 * Author: Marcus Kabel
 * Purpose: Declare the functions responsible for the
 * mechanics and rules of the Snake game.
 *
 * These functions will be implemented in game.c.
 */

// Initialize the snake and starting game variables
void initializeGame(void);

// Change direction and prevent invalid movement
void changeDirection(int newDirection);

// Move the snake one position in its current direction
void moveSnake(void);

// Generate food at a random unoccupied location
void generateFood(void);

// Return 1 if the snake has consumed food
int checkFoodCollision(void);

// Increase the length of the snake by one segment
void growSnake(void);

// Return 1 if the snake has collided with a wall
int checkWallCollision(void);

// Return 1 if the snake has collided with itself
int checkSelfCollision(void);

// Determine whether the player has reached the winning length
void checkWin(void);

// Update movement, collisions, scoring, and game status
void updateGame(void);

/*
 * Author: Marcus Kabel (function declarations)
 * Implementation: Project partner
 *
 * Purpose: Declare the functions responsible for the
 * visual presentation and keyboard controls using ncurses.
 *
 * These functions will be implemented in display.c.
 */

 // Initialize ncurses and configure the terminal
void initializeDisplay(void);

// Draw the border surrounding the playing area
void drawBorder(void);

// Draw the head and body of the snake
void drawSnake(void);

// Draw the food at its current coordinates
void drawFood(void);

// Display the player's current score and snake length
void drawScore(void);

// Draw the complete game environment
void drawGame(void);

// Read and process keyboard controls
void handleInput(void);

// Display the winning, losing, or quitting message
void showEndScreen(void);

// Close ncurses and restore the terminal
void closeDisplay(void);


// End of header guard
#endif
