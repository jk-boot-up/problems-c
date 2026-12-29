#include "cyclic_shifts.h"

#include <stdbool.h>

bool are_similar(int m, int n, int mat[m][n], int k) {
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (mat[r][c] != mat[r][(c + k) % n]) return false;
        }
    }
    return true;
}
