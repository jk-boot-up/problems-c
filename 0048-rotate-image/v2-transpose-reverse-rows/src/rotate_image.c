#include "rotate_image.h"

#include "util.h"

void rotate(int n, int matrix[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            swap_int(&matrix[i][j], &matrix[j][i]);
        }
    }
    for (int i = 0; i < n; i++) {
        for (int l = 0, r = n - 1; l < r; l++, r--) {
            swap_int(&matrix[i][l], &matrix[i][r]);
        }
    }
}
