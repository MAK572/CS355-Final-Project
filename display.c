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
   




