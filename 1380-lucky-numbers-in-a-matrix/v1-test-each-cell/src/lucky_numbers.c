#include "lucky_numbers.h"

#include <stdbool.h>

#include "vec.h"

static bool is_lucky(int m, int n, int matrix[m][n], int r, int c) {
    for (int i = 0; i < n; i++) {
        if (matrix[r][i] < matrix[r][c]) return false;
    }
    for (int i = 0; i < m; i++) {
        if (matrix[i][c] > matrix[r][c]) return false;
    }
    return true;
}

Vec lucky_numbers(int m, int n, int matrix[m][n]) {
    Vec lucky = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (is_lucky(m, n, matrix, r, c)) vec_push(&lucky, matrix[r][c]);
        }
    }
    return lucky;
}
