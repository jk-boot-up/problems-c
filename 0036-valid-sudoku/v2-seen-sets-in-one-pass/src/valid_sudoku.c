#include "valid_sudoku.h"

#include <stdbool.h>

bool is_valid_sudoku(char *const board[9]) {
    bool rows[9][9] = {{false}}, cols[9][9] = {{false}}, boxes[9][9] = {{false}};
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (board[r][c] == '.') continue;
            int d = board[r][c] - '1', b = r / 3 * 3 + c / 3;
            if (rows[r][d] || cols[c][d] || boxes[b][d]) return false;
            rows[r][d] = cols[c][d] = boxes[b][d] = true;
        }
    }
    return true;
}
