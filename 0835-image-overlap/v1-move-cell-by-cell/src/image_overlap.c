#include "image_overlap.h"

#include "util.h"

int largest_overlap(int n, int img1[n][n], int img2[n][n]) {
    int best = 0;
    for (int dy = -n + 1; dy < n; dy++) {
        for (int dx = -n + 1; dx < n; dx++) {
            int overlap = 0;
            for (int r = imax(0, -dy); r < imin(n, n - dy); r++) {
                for (int c = imax(0, -dx); c < imin(n, n - dx); c++) overlap += img1[r][c] & img2[r + dy][c + dx];
            }
            best = imax(best, overlap);
        }
    }
    return best;
}
