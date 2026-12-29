#ifndef SUDOKU_H
#define SUDOKU_H

#define MAX_HISTORY 400

typedef struct {
    int row, col, prev_val;
} Move;

typedef struct {
    int board[9][9];
    int fixed[9][9];
    int solution[9][9];
    int conflict[9][9];
    Move history[MAX_HISTORY];
    int history_top;
    int solved;
} SudokuGame;

void generate_puzzle(SudokuGame *game, const char *level);

int  is_valid_move(int grid[9][9], int row, int col, int val);

int  sudoku_solve(int grid[9][9]);

int  sudoku_set_cell(SudokuGame *game, int row, int col, int val);

int  sudoku_erase_cell(SudokuGame *game, int row, int col);

int  sudoku_undo(SudokuGame *game);

int  sudoku_hint(SudokuGame *game, int *row, int *col, int *val);

void sudoku_restart(SudokuGame *game);

#endif
