# Sudoku-Game-in-C
A Sudoku game with its logic written in C and a browser-based interface. The C program runs a small local web server (Winsock) and opens the game in your browser.

## Features
- Easy, Medium and Hard puzzles, each with one solution
- Backtracking solver
- Clashing numbers highlighted in red
- Hint, Undo, Erase and Restart
- Timer and completion message
- Mouse and keyboard controls

## Tech Stack
- **Backend:** C, Winsock
- **Frontend:** HTML, CSS, JavaScript
- **IDE:** Dev-C++ (MinGW), Windows

## Project Structure
| File | Purpose |
|---|---|
| `sudoku_server.c` | Web server and request handling |
| `sudoku.h` | Data structures and function declarations |
| `sudoku.c` | Puzzle generation, validation, solver, hint, undo |
| `index.html` | Page layout |
| `style.css` | Styling and animations |
| `script.js` | User actions and calls to the server |
| `SudokuProject.dev` | Dev-C++ project file |

## How to Run
1. Download or clone this repository.
2. Open `SudokuProject.dev` in Dev-C++.
3. Press **F11** to compile and run.
4. The game opens at `http://127.0.0.1:8080/`. Keep the console window open while playing.

If you get linker errors, add `-lws2_32` under **Project Options > Parameters > Linker**.

## Controls
| Key | Action |
|---|---|
| 1–9 | Enter a number |
| Backspace / Delete | Erase |
| Arrow keys | Move between cells |

## Concepts Used
2D arrays, structures, pointers, recursion, backtracking, stacks and socket programming.

## Limitations
- Windows only
- One game at a time, shared by all browser tabs
