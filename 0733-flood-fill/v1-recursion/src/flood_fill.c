#include "flood_fill.h"

static void fill(int m, int n, int image[m][n], int r, int c, int old, int color) {
    if (r < 0 || c < 0 || r == m || c == n || image[r][c] != old) return;
    image[r][c] = color;
    fill(m, n, image, r - 1, c, old, color);
    fill(m, n, image, r + 1, c, old, color);
    fill(m, n, image, r, c - 1, old, color);
    fill(m, n, image, r, c + 1, old, color);
}

void flood_fill(int m, int n, int image[m][n], int sr, int sc, int color) {
    if (image[sr][sc] != color) fill(m, n, image, sr, sc, image[sr][sc], color);
}
