# Sudoku Solver in C

A console-based Sudoku Solver developed in C using the backtracking algorithm.

## Features

- Sudoku puzzle solving using backtracking
- Easy, Medium, and Hard difficulty levels
- Mistake detection
- Invalid cell highlighting
- Hint system
- File handling for puzzles
- Undo and Redo functionality
- Solve-time tracking
- Player leaderboard
- Persistent leaderboard storage
- Windows console interface

## Technologies Used

- C Programming
- Backtracking Algorithm
- Arrays
- Structures
- File Handling
- Windows API
- Console I/O

## How It Works

The program loads a Sudoku puzzle based on the selected difficulty level and validates the user's input. It then uses a recursive backtracking algorithm to find a valid solution.

## How to Run

### Requirements

- Windows OS
- GCC / MinGW or Visual Studio
- C compiler

Compile:

```bash
gcc sudokufinalfully.c -o sudoku.exe
