#include "diagonal_sort.h"

#include "util.h"

/* Sorts the diagonal that begins in this cell. */
static void sort(int m, int n, int mat[m][n], int row, int col) {
    int count[101] = {0}, length = imin(m - row, n - col);
    for (int i = 0; i < length; i++) count[mat[row + i][col + i]]++;
    for (int i = 0, value = 0; i < length; i++) {
        while (count[value] == 0) value++;
        count[value]--;
        mat[row + i][col + i] = value;
    }
}

void diagonal_sort(int m, int n, int mat[m][n]) {
    for (int c = 0; c < n; c++) sort(m, n, mat, 0, c);
    for (int r = 1; r < m; r++) sort(m, n, mat, r, 0);
}
