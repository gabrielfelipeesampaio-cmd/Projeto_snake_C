all:
	gcc -Wall -Wextra -std=c11 -g $(wildcard src/*.c) -o snake.exe