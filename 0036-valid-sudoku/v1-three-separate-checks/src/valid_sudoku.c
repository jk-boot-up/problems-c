#include "valid_sudoku.h"

#include <stdbool.h>

static bool repeats(const char group[9]) {
    bool seen[10] = {false};
    for (int k = 0; k < 9; k++) {
        if (group[k] == '.') continue;
        if (seen[group[k] - '0']) return true;
        seen[group[k] - '0'] = true;
    }
    return false;
}

bool is_valid_sudoku(char *const board[9]) {
    for (int i = 0; i < 9; i++) {
        char column[9], box[9];
        for (int k = 0; k < 9; k++) {
            column[k] = board[k][i];
            box[k] = board[i / 3 * 3 + k / 3][i % 3 * 3 + k % 3];
        }
        if (repeats(board[i]) || repeats(column) || repeats(box)) return false;
    }
    return true;
}
