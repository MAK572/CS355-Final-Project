/*
 * Author: Marcus Kabel
 * Course: CS355 - Systems Programming
 * Project: Snake Game
 * File: display.c
 *
 * Purpose:
 * Handles the terminal display, keyboard input,
 * score display, and game ending screen.
 */

#include <ncurses.h>
#include "game.h"

/*
 * Author: Marcus Kabel
 * Function: initializeDisplay()
 * Purpose:
 * Initializes the ncurses library and configures
 * the terminal for keyboard input and graphics.
 */

 void initializeDisplay(void) {

    // Initialize the ncurses library
    initscr();

    // Allow keyboard input
    cbreak();

    // Prevent typed characters from appearing
    noecho();

    // Hides the terminal cursor
    curs_set(0);

    // Enables arrow key input
    keypad(stdscr, TRUE);

    // Prevents the game from waiting for keyboard input
    nodelay(stdscr, TRUE);
}

/*
 * Author: Marcus Kabel
 * Function: drawBorder()
 * Purpose:
 * Draws the visible border surrounding the playing area.
 */

 void drawBorder(void) {

    //Horizontal borders
  for (int x = 0; x < WIDTH + 2; x++) {

        // Draw the top border
        mvaddch(2, x, '#');

        // Draw the bottom border
        mvaddch(HEIGHT + 3, x, '#');
    }

    // Vertical borders
     for (int y = 0; y < HEIGHT + 2; y++) {

        // Draw the left border
        mvaddch(y + 2, 0, '#');

        // Draw the right border
        mvaddch(y + 2, WIDTH + 1, '#');
    }
}
   
/*
 * Author: Marcus Kabel
 * Function: drawSnake()
 * Purpose:
 * Draws the head and body of the snake using
 * the coordinates stored in the snake arrays.
 */

void drawSnake(void) {

    // Loops through each segment of the snake to display it
        for (int i = 0; i < snakeLength; i++) {

    // Make sure the segment is inside the playing area
     if (snakeX[i] >= 0 && snakeX[i] < WIDTH &&
            snakeY[i] >= 0 && snakeY[i] < HEIGHT) {

    // Draw the head of the snake
     if (i == 0) {

                mvaddch(snakeY[i] + 3,
                        snakeX[i] + 1, '@');
            }

            // Draw the body of the snake
            else {

                mvaddch(snakeY[i] + 3,
                        snakeX[i] + 1, 'O');
            }
        }
    }
}

/*
 * Author: Marcus Kabel
 * Function: drawFood()
 * Purpose:
 * Displays the food at its current coordinates
 * inside the playing area.
 */

 void drawFood(void) {

    // Only display food if the player has not won
    if (gameWon == 0) {

        // Draw the food at its current location
        mvaddch(foodY + 3, foodX + 1, '*');
    }
}

/*
 * Author: Marcus Kabel
 * Function: drawScore()
 * Purpose:
 * Displays the player's current score, snake
 * length, and the length required to win.
 */
 void drawScore(void) {

    // Display the game title
    mvprintw(0, 0, "CS355 - SNAKE GAME");

    // Display the score and current snake length
    mvprintw(1, 0, "Score: %d  Length: %d/%d",
             score, snakeLength, WIN_LENGTH);
}

/*
 * Author: Marcus Kabel
 * Function: drawGame()
 * Purpose:
 * Updates the terminal display by drawing all
 * current game elements and keyboard controls.
 */

 void drawGame(void) {

    // Clear the previous game display
    erase();

    // Display the title and score
    drawScore();

    // Display the playing area border
    drawBorder();

    // Display the food
    drawFood();

    // Display the snake
    drawSnake();

    // Display the keyboard controls
    mvprintw(HEIGHT + 5, 0,
             "WASD / Arrows: Move   Q: Quit");

    // Update the visible terminal screen
    refresh();
}



