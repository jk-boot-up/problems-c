//// h
/* Fills the '.' cells of a sudoku that has exactly one solution. Each row is a string of nine characters. */
void solve_sudoku(char board[9][10]);
//// v1
static bool fits(char board[9][10], int r, int c, char digit) {
    for (int k = 0; k < 9; k++) {
        if (board[r][k] == digit || board[k][c] == digit) return false;
        if (board[r / 3 * 3 + k / 3][c / 3 * 3 + k % 3] == digit) return false;
    }
    return true;
}

static bool solve(char board[9][10], int cell) {
    if (cell == 81) return true;
    int r = cell / 9, c = cell % 9;
    if (board[r][c] != '.') return solve(board, cell + 1);
    for (char digit = '1'; digit <= '9'; digit++) {
        if (!fits(board, r, c, digit)) continue;
        board[r][c] = digit;
        if (solve(board, cell + 1)) return true;
        board[r][c] = '.';
    }
    return false;
}

void solve_sudoku(char board[9][10]) {
    solve(board, 0);
}
//// v2
typedef struct {
    int rows[9], cols[9], boxes[9]; /* one bit per digit in use */
    int empty[81], count;           /* the empty cells */
} State;

static void toggle(State *s, int r, int c, int d) {
    s->rows[r] ^= 1 << d;
    s->cols[c] ^= 1 << d;
    s->boxes[r / 3 * 3 + c / 3] ^= 1 << d;
}

static bool solve(char board[9][10], State *s, int k) {
    if (k == s->count) return true;
    int r = s->empty[k] / 9, c = s->empty[k] % 9;
    int used = s->rows[r] | s->cols[c] | s->boxes[r / 3 * 3 + c / 3];
    for (int d = 0; d < 9; d++) {
        if (used >> d & 1) continue;
        toggle(s, r, c, d);
        board[r][c] = (char)('1' + d);
        if (solve(board, s, k + 1)) return true;
        toggle(s, r, c, d);
    }
    board[r][c] = '.';
    return false;
}

void solve_sudoku(char board[9][10]) {
    State s = {0};
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (board[r][c] == '.') s.empty[s.count++] = 9 * r + c;
            else toggle(&s, r, c, board[r][c] - '1');
        }
    }
    solve(board, &s, 0);
}
//// test
TEST(classic) {
    char board[9][10] = {"53..7....", "6..195...", ".98....6.", "8...6...3", "4..8.3..1",
                         "7...2...6", ".6....28.", "...419..5", "....8..79"};
    const char *solved[] = {"534678912", "672195348", "198342567", "859761423", "426853791",
                            "713924856", "961537284", "287419635", "345286179"};
    solve_sudoku(board);
    for (int i = 0; i < 9; i++) CHECK_STR(solved[i], board[i]);
}
