#include "minesweeper.h"
#include "test.h"

static void check(const char *expected, int row, int col, int m, int n, char board[m][n + 1]) {
    char text[64] = "";
    update_board(m, n, board, row, col);
    for (int i = 0; i < m; i++) strcat(strcat(text, board[i]), "/");
    CHECK_STR(expected, text);
}

TEST(examples) {
    check("B1E1B/B1M1B/B111B/BBBBB/", 3, 0, CGRID(5, "EEEEE", "EEMEE", "EEEEE", "EEEEE"));
    check("B1E1B/B1X1B/B111B/BBBBB/", 1, 2, CGRID(5, "B1E1B", "B1M1B", "B111B", "BBBBB"));
    check("2M/ME/", 0, 0, CGRID(2, "EM", "ME"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
