#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sudoku.h"

int is_valid_move(int grid[9][9], int row, int col, int val) {
    int i, r, c;
    if (val < 1 || val > 9) return 0;
    for (i = 0; i < 9; i++) {
        if (i != col && grid[row][i] == val) return 0;
        if (i != row && grid[i][col] == val) return 0;
    }
    for (r = row / 3 * 3; r < row / 3 * 3 + 3; r++)
        for (c = col / 3 * 3; c < col / 3 * 3 + 3; c++)
            if ((r != row || c != col) && grid[r][c] == val) return 0;
    return 1;
}

static int find_best_cell(int grid[9][9], int *row, int *col) {
    int r, c, v, n, best = 10;
    for (r = 0; r < 9; r++) {
        for (c = 0; c < 9; c++) {
            if (grid[r][c] != 0) continue;
            n = 0;
            for (v = 1; v <= 9; v++) n += is_valid_move(grid, r, c, v);
            if (n < best) { best = n; *row = r; *col = c; }
        }
    }
    return best < 10;
}

static void shuffle(int *a, int n) {
    int i, j, t;
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        t = a[i]; a[i] = a[j]; a[j] = t;
    }
}

static int backtrack(int grid[9][9], int random) {
    int r = 0, c = 0, i;
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    if (!find_best_cell(grid, &r, &c)) return 1;
    if (random) shuffle(nums, 9);
    for (i = 0; i < 9; i++) {
        if (!is_valid_move(grid, r, c, nums[i])) continue;
        grid[r][c] = nums[i];
        if (backtrack(grid, random)) return 1;
        grid[r][c] = 0;
    }
    return 0;
}

int sudoku_solve(int grid[9][9]) {
    return backtrack(grid, 0);
}

static int count_solutions(int grid[9][9]) {
    int r = 0, c = 0, v, total = 0;
    if (!find_best_cell(grid, &r, &c)) return 1;
    for (v = 1; v <= 9 && total < 2; v++) {
        if (!is_valid_move(grid, r, c, v)) continue;
        grid[r][c] = v;
        total += count_solutions(grid);
        grid[r][c] = 0;
    }
    return total;
}

static void update_status(SudokuGame *game) {
    int r, c, v;
    game->solved = 1;
    for (r = 0; r < 9; r++) {
        for (c = 0; c < 9; c++) {
            v = game->board[r][c];
            game->conflict[r][c] = v != 0 && !is_valid_move(game->board, r, c, v);
            if (v == 0 || game->conflict[r][c]) game->solved = 0;
        }
    }
}

void generate_puzzle(SudokuGame *game, const char *level) {
    static int seeded = 0;
    int order[81], i, r, c, backup, removed = 0, target = 42;

    if (!seeded) { srand((unsigned int)time(NULL)); seeded = 1; }
    if (strcmp(level, "easy") == 0) target = 32;
    else if (strcmp(level, "hard") == 0) target = 52;

    memset(game, 0, sizeof(*game));
    backtrack(game->board, 1);

    for (i = 0; i < 81; i++) order[i] = i;
    shuffle(order, 81);
    for (i = 0; i < 81 && removed < target; i++) {
        r = order[i] / 9;
        c = order[i] % 9;
        backup = game->board[r][c];
        game->board[r][c] = 0;
        if (count_solutions(game->board) == 1) removed++;
        else game->board[r][c] = backup;
    }

    for (r = 0; r < 9; r++)
        for (c = 0; c < 9; c++)
            game->fixed[r][c] = game->board[r][c] != 0;
    update_status(game);
}

static int change_cell(SudokuGame *game, int row, int col, int val) {
    Move m;
    if (row < 0 || row > 8 || col < 0 || col > 8) return 0;
    if (game->fixed[row][col] || game->board[row][col] == val) return 0;

    if (game->history_top == MAX_HISTORY) {
        memmove(game->history, game->history + 1,
                (MAX_HISTORY - 1) * sizeof(Move));
        game->history_top--;
    }
    m.row = row;
    m.col = col;
    m.prev_val = game->board[row][col];
    game->history[game->history_top++] = m;
    game->board[row][col] = val;
    update_status(game);
    return 1;
}

int sudoku_set_cell(SudokuGame *game, int row, int col, int val) {
    if (val < 1 || val > 9) return 0;
    return change_cell(game, row, col, val);
}

int sudoku_erase_cell(SudokuGame *game, int row, int col) {
    return change_cell(game, row, col, 0);
}

int sudoku_undo(SudokuGame *game) {
    Move m;
    if (game->history_top == 0) return 0;
    m = game->history[--game->history_top];
    game->board[m.row][m.col] = m.prev_val;
    update_status(game);
    return 1;
}

int sudoku_hint(SudokuGame *game, int *row, int *col, int *val) {
    int grid[9][9], cells[81], r, c, n = 0, pick;
    for (r = 0; r < 9; r++)
        for (c = 0; c < 9; c++)
            grid[r][c] = game->fixed[r][c] ? game->board[r][c] : 0;
    if (!sudoku_solve(grid)) return 0;

    for (r = 0; r < 9; r++)
        for (c = 0; c < 9; c++)
            if (game->board[r][c] != grid[r][c]) cells[n++] = r * 9 + c;
    if (n == 0) return 0;

    pick = cells[rand() % n];
    *row = pick / 9;
    *col = pick % 9;
    *val = grid[*row][*col];
    return change_cell(game, *row, *col, *val);
}

void sudoku_restart(SudokuGame *game) {
    int r, c;
    for (r = 0; r < 9; r++)
        for (c = 0; c < 9; c++)
            if (!game->fixed[r][c]) game->board[r][c] = 0;
    game->history_top = 0;
    update_status(game);
}
