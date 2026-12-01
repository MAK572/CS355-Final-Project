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
#include <stdlib.h>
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

    /*
 * Author: Marcus Kabel
 * Purpose: Test the progressive scoring multiplier
 * as the snake consumes additional food.
 */

initializeGame();

srand(1);

int validMultiplier = 1;

// Simulate consuming 30 food items
for (int i = 0; i < 30; i++) {

    int previousScore = score;

    // Calculate expected points
    int expectedPoints = (i / 5) + 1;

    // Simulate movement and food consumption
    moveSnake();
    growSnake();

    // Calculate the points received
    int pointsReceived = score - previousScore;

    // Check normal points or points with bonus
    if (pointsReceived != expectedPoints &&
        pointsReceived != expectedPoints + 5) {

        validMultiplier = 0;
    }
}

if (validMultiplier == 1 && snakeLength == 33) {

    printf("Test 11 - Progressive Scoring: PASS\n");

} else {

    printf("Test 11 - Progressive Scoring: FAIL\n");
}

/*
 * Author: Marcus Kabel
 * Purpose: Verify that random bonus points are
 * awarded and occur at a reasonable frequency.
 */

initializeGame();

srand(2);

int bonusCount = 0;
int totalFood = 0;

// Simulate multiple games
for (int j = 0; j < 100; j++) {

    initializeGame();

    // Use a different random seed for each simulation
    srand(j + 1);

    // Simulate consuming 30 food items
    for (int i = 0; i < 30; i++) {

        int previousScore = score;
        int expectedPoints = (i / 5) + 1;

        moveSnake();
        growSnake();

        int pointsReceived = score - previousScore;

        // Check if bonus points were awarded
        if (pointsReceived == expectedPoints + 5) {

            bonusCount++;
        }

        totalFood++;
    }
}

// Calculate the percentage of bonus rewards
double bonusPercentage =
    (double)bonusCount / totalFood * 100;

printf("Bonus percentage: %.2f%%\n", bonusPercentage);

// Verify that the bonus percentage is reasonable
if (bonusPercentage >= 7.0 &&
    bonusPercentage <= 13.0) {

    printf("Test 12 - Random Bonus Points: PASS\n");

} else {

    printf("Test 12 - Random Bonus Points: FAIL\n");
}

/*
 * Author: Marcus Kabel
 * Purpose: Verify that food becomes more likely
 * to appear along the edges as difficulty increases.
 */

int edgeCounts[4] = {0, 0, 0, 0};
int validPlacement = 1;

initializeGame();

srand(3);

/*
 * Author: Marcus Kabel
 * Purpose: Test food placement at each of the
 * four difficulty levels.
 */

for (int level = 0; level < 4; level++) {

    // Increase food consumed for each difficulty level
    if (level > 0) {

        for (int i = 0; i < 10; i++) {

            moveSnake();
            growSnake();
        }
    }

    // Generate 1000 food positions at each level
    for (int i = 0; i < 1000; i++) {

        generateFood();

        // Check if food appears along an edge
        if (foodX == 0 || foodX == WIDTH - 1 ||
            foodY == 0 || foodY == HEIGHT - 1) {

            edgeCounts[level]++;
        }

        // Check that food remains inside the playing area
        if (foodX < 0 || foodX >= WIDTH ||
            foodY < 0 || foodY >= HEIGHT) {

            validPlacement = 0;
        }

        // Check that food does not overlap the snake
        for (int j = 0; j < snakeLength; j++) {

            if (foodX == snakeX[j] &&
                foodY == snakeY[j]) {

                validPlacement = 0;
            }
        }
    }
}

// Display results for each difficulty level
printf("Easy edge placements: %d/1000\n", edgeCounts[0]);
printf("Medium edge placements: %d/1000\n", edgeCounts[1]);
printf("Hard edge placements: %d/1000\n", edgeCounts[2]);
printf("Expert edge placements: %d/1000\n", edgeCounts[3]);

// Verify that edge placement increases with difficulty
if (edgeCounts[0] < edgeCounts[1] &&
    edgeCounts[1] < edgeCounts[2] &&
    edgeCounts[2] < edgeCounts[3] &&
    validPlacement == 1) {

    printf("Test 13 - Progressive Difficulty: PASS\n");

} else {

    printf("Test 13 - Progressive Difficulty: FAIL\n");
}

    printf("\nTesting Complete\n");

    return 0;
}