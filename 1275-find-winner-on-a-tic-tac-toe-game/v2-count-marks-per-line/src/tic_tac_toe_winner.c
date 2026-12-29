#include "tic_tac_toe_winner.h"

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
