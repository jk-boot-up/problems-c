//// h
/* The players A and B put their marks in turn on the n fields {row, column}. Returns "A", "B", "Draw" or "Pending". */
const char *tictactoe(int (*moves)[2], int n);
//// v1
const char *tictactoe(int (*moves)[2], int n) {
    static const int LINES[8][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};
    char board[9] = {0};
    for (int i = 0; i < n; i++) board[3 * moves[i][0] + moves[i][1]] = i % 2 == 0 ? 'A' : 'B';
    for (int i = 0; i < 8; i++) {
        char a = board[LINES[i][0]], b = board[LINES[i][1]], c = board[LINES[i][2]];
        if (a && a == b && b == c) return a == 'A' ? "A" : "B";
    }
    return n == 9 ? "Draw" : "Pending";
}
//// v2
const char *tictactoe(int (*moves)[2], int n) {
    int rows[3] = {0}, cols[3] = {0}, down = 0, up = 0; /* A counts 1, B counts -1 */
    for (int i = 0; i < n; i++) {
        int r = moves[i][0], c = moves[i][1], p = i % 2 == 0 ? 1 : -1;
        rows[r] += p;
        cols[c] += p;
        if (r == c) down += p;
        if (r + c == 2) up += p;
        if (rows[r] == 3 * p || cols[c] == 3 * p || down == 3 * p || up == 3 * p) return p == 1 ? "A" : "B";
    }
    return n == 9 ? "Draw" : "Pending";
}
//// test
TEST(examples) {
    CHECK_STR("A", tictactoe(ROWS(2, {0, 0}, {2, 0}, {1, 1}, {2, 1}, {2, 2})));
    CHECK_STR("B", tictactoe(ROWS(2, {0, 0}, {1, 1}, {0, 1}, {0, 2}, {1, 0}, {2, 0})));
    CHECK_STR("Draw", tictactoe(ROWS(2, {0, 0}, {1, 1}, {2, 0}, {1, 0}, {1, 2}, {2, 1}, {0, 1}, {0, 2}, {2, 2})));
    CHECK_STR("Pending", tictactoe(ROWS(2, {0, 0}, {1, 1})));
}
