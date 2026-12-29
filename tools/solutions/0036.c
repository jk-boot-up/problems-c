//// h
/* board holds 9 rows of digits and '.'. Returns whether no digit repeats in a row, a column or a 3x3 box. */
bool is_valid_sudoku(char *const board[9]);
//// v1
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
//// v2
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
//// test
#define VALID_REST ".98....6.", "8...6...3", "4..8.3..1", "7...2...6", ".6....28.", "...419..5", "....8..79"

TEST(valid_board) {
    CHECK(is_valid_sudoku((char *[]){"53..7....", "6..195...", VALID_REST}));
}

TEST(duplicate_in_column) {
    CHECK(!is_valid_sudoku((char *[]){"83..7....", "6..195...", VALID_REST}));
}

TEST(duplicate_in_box) {
    CHECK(!is_valid_sudoku((char *[]){"53..7....", "6.5195...", VALID_REST}));
}
