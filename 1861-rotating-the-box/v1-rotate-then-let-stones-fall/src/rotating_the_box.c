#include "rotating_the_box.h"

void rotate_the_box(int m, int n, char box[m][n + 1], char out[n][m + 1]) {
    for (int c = 0; c < n; c++) {
        for (int r = 0; r < m; r++) out[c][m - 1 - r] = box[r][c];
        out[c][m] = '\0';
    }
    for (int r = n - 2; r >= 0; r--) {
        for (int c = 0; c < m; c++) {
            for (int at = r; at + 1 < n && out[at][c] == '#' && out[at + 1][c] == '.'; at++) {
                out[at][c] = '.';
                out[at + 1][c] = '#';
            }
        }
    }
}
