#include "tic_tac_toe_winner.h"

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
