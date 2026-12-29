#include "rotating_the_box.h"

#include <stdlib.h>
#include <string.h>

void rotate_the_box(int m, int n, char box[m][n + 1], char out[n][m + 1]) {
    for (int c = 0; c < n; c++) {
        memset(out[c], '.', (size_t)m);
        out[c][m] = '\0';
    }
    for (int r = 0; r < m; r++) {
        int lowest = n - 1; /* lowest free place */
        for (int c = n - 1; c >= 0; c--) {
            if (box[r][c] == '#') out[lowest--][m - 1 - r] = '#';
            if (box[r][c] == '*') {
                out[c][m - 1 - r] = '*';
                lowest = c - 1;
            }
        }
    }
}
