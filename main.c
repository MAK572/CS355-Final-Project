/*
 * Author: Marcus Kabel
 * Course: CS355 - Systems Programming
 * Project: Snake Game
 * File: main.c
 *
 * Purpose:
 * Initializes the game and controls the main
 * game loop until the player wins, loses,
 * or chooses to quit.
 */

#include <ncurses.h>
#include "game.h"

/*
 * Author: Marcus Kabel
 * Function: main()
 * Purpose:
 * Connects the game logic, display, and
 * keyboard input into a complete game.
 */


 int main(void) {

    // Initialize the game variables
    initializeGame();

    // Initialize the ncurses display
    initializeDisplay();

    // Verify that the terminal is large enough
    if (LINES < HEIGHT + 6 ||
    COLS < (WIDTH + 2) * 2 + 1) {

        closeDisplay();

        printf("Please enlarge the terminal and restart the game.\n");

        return 1;
    }

    // Draw the initial game display
    drawGame();

    // Continues running the game until player wins, loses, or quits
     while (gameOver == 0 && quitGame == 0) {

        // Wait for the predefined movement interval
        napms(GAME_SPEED);

        // Read keyboard input
        handleInput();

        // Stop the game if the player chooses to quit
        if (quitGame == 1) {

            break;
        }

        // Update movement and check for collisions
        updateGame();

        // Draw the updated game display
        drawGame();
    }

    // Display the final game result
    showEndScreen();

    // Restore the terminal to its normal state
    closeDisplay();

    return 0;
}