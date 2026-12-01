# Author: Marcus Kabel
# Course: CS355 - Systems Programming
# Project: Snake Game
# File: Makefile
#
# Purpose:
# Compiles the Snake game, runs independent game
# logic tests, and removes generated files.

# Compile the complete Snake game
snake: main.c game.c display.c game.h
	gcc -Wall -Wextra main.c game.c display.c -o snake -lncurses

# Compile the independent testing program
test_game: game.c test_game.c game.h
	gcc -Wall -Wextra game.c test_game.c -o test_game

# Execute the game logic tests
test: test_game
	./test_game

# Remove compiled files
clean:
	rm -f snake test_game *.o

.PHONY: test clean