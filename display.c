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

    /*
 * Author: Marcus Kabel
 * Purpose: Initialize color pairs for the snake,
 * food, border, score, and keyboard instructions.
 */

if (has_colors()) {

   // Enable ncurses color support
    start_color();

    // Use the terminal's default background color
    use_default_colors();

    // Define the color pairs
    init_pair(1, COLOR_GREEN, -1);
    init_pair(2, COLOR_RED, -1);
    init_pair(3, COLOR_CYAN, -1);
    init_pair(4, COLOR_YELLOW, -1);
    init_pair(5, COLOR_WHITE, -1);
}

}

/*
 * Author: Marcus Kabel
 * Function: drawBorder()
 * Purpose:
 * Draws the visible border surrounding the playing area.
 */

 void drawBorder(void) {

    // Enable the cyan border color
    attron(COLOR_PAIR(3));

    //Horizontal borders
  for (int x = 0; x < (WIDTH + 2) * 2; x++) {

        // Draw the top border
        mvaddch(2, x, '#');

        // Draw the bottom border
        mvaddch(HEIGHT + 3, x, '#');
    }

    //Vertical Borders
    for (int y = 0; y < HEIGHT + 2; y++) {

    // Draw the left border
    mvaddstr(y + 2, 0, "##");

    // Draw the right border
    mvaddstr(y + 2, (WIDTH + 1) * 2, "##");
}
    // Disable the cyan border color
    attroff(COLOR_PAIR(3));
}
   
/*
 * Author: Marcus Kabel
 * Function: drawSnake()
 * Purpose:
 * Draws the head and body of the snake using
 * the coordinates stored in the snake arrays.
 */

void drawSnake(void) {

    // Enable the green snake color
    attron(COLOR_PAIR(1));

    // Loops through each segment of the snake to display it
        for (int i = 0; i < snakeLength; i++) {

    // Make sure the segment is inside the playing area
     if (snakeX[i] >= 0 && snakeX[i] < WIDTH &&
            snakeY[i] >= 0 && snakeY[i] < HEIGHT) {

    // Draw the head of the snake
     if (i == 0) {

        // Make the snake head bold
        attron(A_BOLD);

                mvaddstr(snakeY[i] + 3,
                    (snakeX[i] + 1) * 2, "@@");

            // Disable bold formatting
            attroff(A_BOLD);       

            }

            // Draw the body of the snake
            else {

                mvaddstr(snakeY[i] + 3,
                    (snakeX[i] + 1) * 2, "OO");
            }
        }
    }

    // Disable the green snake color
    attroff(COLOR_PAIR(1));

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

        // Enable red color and bold formatting
        attron(COLOR_PAIR(2));
         attron(A_BOLD);

        // Draw the food at its current location
        mvaddstr(foodY + 3, (foodX + 1) * 2, "**");

        // Disable red color and bold formatting
        attroff(A_BOLD);
        attroff(COLOR_PAIR(2));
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

    // Enable cyan color and bold formatting
    attron(COLOR_PAIR(3));
    attron(A_BOLD);

    // Display the game title
    mvprintw(0, 0, "CS355 - SNAKE GAME");

    // Disable cyan color and bold formatting
    attroff(A_BOLD);
    attroff(COLOR_PAIR(3));

    // Enable yellow color
    attron(COLOR_PAIR(4));

    // Display the score and current snake length
    mvprintw(1, 0, "Score: %d  Length: %d/%d",
             score, snakeLength, WIN_LENGTH);

    // Disable yellow color
    attroff(COLOR_PAIR(4));
}

/*
 * Author: Marcus Kabel
 * Function: drawGame()
 * Purpose:
 * Updates the terminal display by drawing all
 * current game elements and keyboard controls.
 */

 void drawGame(void) {

     // Reset terminal color and formatting attributes
    attrset(A_NORMAL);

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

    // Enable white color
    attron(COLOR_PAIR(5));

    // Display the keyboard controls
    mvprintw(HEIGHT + 5, 0,
             "WASD / Arrows: Move   Q: Quit");

    // Disable white color
    attroff(COLOR_PAIR(5));         

    // Update the visible terminal screen
    refresh();
}

/*
 * Author: Marcus Kabel
 * Function: handleInput()
 * Purpose:
 * Reads keyboard input and changes the snake's
 * direction or allows the player to quit.
 */

 void handleInput(void) {

    // Read the current keyboard input
    int key = getch();

    // Determine which key was pressed, performs the action
     switch (key) {

        // Move the snake up
        case KEY_W:
        case 'W':
        case KEY_UP:
            changeDirection(UP);
            break;

        // Move the snake down
        case KEY_S:
        case 'S':
        case KEY_DOWN:
            changeDirection(DOWN);
            break;

        // Move the snake left
        case KEY_A:
        case 'A':
        case KEY_LEFT:
            changeDirection(LEFT);
            break;

        // Move the snake right
        case KEY_D:
        case 'D':
        case KEY_RIGHT:
            changeDirection(RIGHT);
            break;

        // Allow the player to quit
        case KEY_Q:
        case 'Q':
            quitGame = 1;
            break;
    }
}

/*
 * Author: Marcus Kabel
 * Function: showEndScreen()
 * Purpose:
 * Displays the final game result, score,
 * and snake length before exiting.
 */

 void showEndScreen(void) {

    // Clear the game display
    clear();

    //Determines how the games ended, displays appropriate messages

      // Check if the player quit
    if (quitGame == 1) {

        mvprintw(2, 0, "Game Quit");
    }

    // Check if the player won
    else if (gameWon == 1) {

        // Enable green color and bold formatting
        attron(COLOR_PAIR(1));
        attron(A_BOLD);

        mvprintw(2, 0, "Congratulations! You Win!");

        // Disable green color and bold formatting
        attroff(A_BOLD);
        attroff(COLOR_PAIR(1));
    }

    // Otherwise the player lost
    else {

        // Enable red color and bold formatting
        attron(COLOR_PAIR(2));
        attron(A_BOLD);

        mvprintw(2, 0, "Game Over! You Lose!");

        // Disable red color and bold formatting
        attroff(A_BOLD);
        attroff(COLOR_PAIR(2));
    }

    // Display the player's final score
    mvprintw(4, 0, "Final Score: %d", score);

    // Display the snake's final length
    mvprintw(5, 0, "Final Length: %d", snakeLength);

    // Display instructions for exiting
    mvprintw(7, 0, "Press ENTER to exit.");

    // Update the terminal screen
    refresh();

    // Allow the program to wait for keyboard input
    nodelay(stdscr, FALSE);

    // Clear any remaining keyboard input
    flushinp();

     /*
     * Author: Marcus Kabel
    * Purpose: Wait for the player to press ENTER
    * to prevent movement keys from accidentally
    * closing the ending screen.
    */

        int key;

        // Wait for the player to press ENTER
        do {

        key = getch();

        } while (key != '\n' && key != '\r' &&
         key != KEY_ENTER);

}

/*
 * Author: Marcus Kabel
 * Function: closeDisplay()
 * Purpose:
 * Closes the ncurses library and restores
 * the terminal to its normal operating state.
 */

 void closeDisplay(void) {

    // End the ncurses session
    endwin();
}



