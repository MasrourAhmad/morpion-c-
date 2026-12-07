# Morpion (Tic-Tac-Toe) in C

A console tic-tac-toe game written in C: two players, or play against the computer (bonus).

School project, due 13/12/2026.

## Rules

- Two players, X and O, take turns placing their symbol on a 3 × 3 grid. X always starts.
- Cells are numbered 1 to 9, left to right and top to bottom. The player types the number of the cell they want.
- A player wins by lining up 3 symbols in a row, a column, or a diagonal.
- If all 9 cells are filled with no winner, the game is a draw.

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

## Build and run

```
gcc -Wall -Wextra -std=c99 -o morpion morpion.c
./morpion
```

## Features

- 2D array grid and a turn-based game loop with win and draw detection.
- Input validation: letters, numbers outside 1 to 9, and occupied cells never crash the program.
- Bonus: play against the computer, using `rand` and `srand`. It wins if it can, blocks X otherwise, then plays randomly.
- Option to play again after each game.

## Author

Masrour Ahmad
