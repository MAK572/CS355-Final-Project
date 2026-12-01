/*
 * Author: Marcus Kabel
 * Course: CS355 - Systems Programming
 * Project: Snake Game
 * File: test_game.c
 *
 * Purpose:
 * Independently tests the core mechanics of the
 * Snake game before integration with the display
 * and keyboard input functions.
 */

#include <stdio.h>
#include "game.h"

/*
 * Author: Marcus Kabel
 * Function: main()
 *
 * Purpose:
 * Tests initialization, movement, direction changes,
 * food consumption, growth, collision detection,
 * and game winning conditions.
 */

int main(void) {

    printf("Starting Snake Game Tests\n\n");

    /*
     * Author: Marcus Kabel
     * Purpose: Test game initialization.
     */

    initializeGame();

    if (snakeLength == 3 &&
        direction == RIGHT &&
        score == 0 &&
        gameOver == 0 &&
        gameWon == 0 &&
        quitGame == 0 &&
        snakeX[0] == WIDTH / 2 &&
        snakeY[0] == HEIGHT / 2) {

        printf("Test 1 - Initialization: PASS\n");

    } else {
        printf("Test 1 - Initialization: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test forward movement and body movement.
     */

    moveSnake();

    if (snakeX[0] == WIDTH / 2 + 1 &&
        snakeX[1] == WIDTH / 2 &&
        snakeX[2] == WIDTH / 2 - 1 &&
        snakeY[0] == HEIGHT / 2) {

        printf("Test 2 - Snake Movement: PASS\n");

    } else {
        printf("Test 2 - Snake Movement: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test reverse direction prevention.
     */

    changeDirection(LEFT);

    if (direction == RIGHT) {

        printf("Test 3 - Reverse Prevention: PASS\n");

    } else {
        printf("Test 3 - Reverse Prevention: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test a valid direction change.
     */

    changeDirection(UP);

    if (direction == UP) {

        printf("Test 4 - Direction Change: PASS\n");

    } else {
        printf("Test 4 - Direction Change: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test food consumption, snake growth,
     * and score increases.
     */

    initializeGame();

    // Place food directly in front of the snake
    foodX = snakeX[0] + 1;
    foodY = snakeY[0];

    updateGame();

    if (snakeLength == 4 &&
    (score == 1 || score == 6) &&
    snakeX[3] == WIDTH / 2 - 2 &&
    snakeY[3] == HEIGHT / 2) {

        printf("Test 5 - Food and Growth: PASS\n");

    } else {
        printf("Test 5 - Food and Growth: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test random food generation and
     * prevent food from appearing on the snake.
     */

    int validFood = 1;

    for (int j = 0; j < 100; j++) {

        generateFood();

        // Check playing area boundaries
        if (foodX < 0 || foodX >= WIDTH ||
            foodY < 0 || foodY >= HEIGHT) {

            validFood = 0;
        }

        // Check each snake segment
        for (int i = 0; i < snakeLength; i++) {

            if (foodX == snakeX[i] &&
                foodY == snakeY[i]) {

                validFood = 0;
            }
        }
    }

    if (validFood == 1) {

        printf("Test 6 - Food Generation: PASS\n");

    } else {
        printf("Test 6 - Food Generation: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test wall collision and losing conditions.
     */

    initializeGame();

    // Position the head next to the right wall
    snakeX[0] = WIDTH - 1;

    updateGame();

    if (gameOver == 1 && gameWon == 0) {

        printf("Test 7 - Wall Collision: PASS\n");

    } else {
        printf("Test 7 - Wall Collision: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test collision with the snake's body.
     */

    initializeGame();

    // Position a body segment on the head
    snakeX[1] = snakeX[0];
    snakeY[1] = snakeY[0];

    if (checkSelfCollision() == 1) {

        printf("Test 8 - Self Collision: PASS\n");

    } else {
        printf("Test 8 - Self Collision: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Test the required winning length.
     */

    initializeGame();

    snakeLength = WIN_LENGTH;

    checkWin();

    if (gameWon == 1 && gameOver == 1) {

        printf("Test 9 - Winning Condition: PASS\n");

    } else {
        printf("Test 9 - Winning Condition: FAIL\n");
    }

    /*
     * Author: Marcus Kabel
     * Purpose: Verify that the snake stops moving
     * when the player quits the game.
     */

    initializeGame();

    int previousX = snakeX[0];
    int previousY = snakeY[0];

    quitGame = 1;

    updateGame();

    if (snakeX[0] == previousX &&
        snakeY[0] == previousY) {

        printf("Test 10 - Quit Condition: PASS\n");

    } else {
        printf("Test 10 - Quit Condition: FAIL\n");
    }

    printf("\nTesting Complete\n");

    return 0;
}