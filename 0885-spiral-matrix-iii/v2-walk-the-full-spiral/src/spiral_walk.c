#include "spiral_walk.h"

void spiral_matrix_iii(int rows, int cols, int r_start, int c_start, int (*out)[2]) {
    int r = r_start, c = c_start, dr = 0, dc = 1, found = 1;
    out[0][0] = r;
    out[0][1] = c;
    for (int side = 0; found < rows * cols; side++) {
        for (int step = 0; step < side / 2 + 1; step++) {
            r += dr;
            c += dc;
            if (r < 0 || r >= rows || c < 0 || c >= cols) continue;
            out[found][0] = r;
            out[found++][1] = c;
        }
        int old = dr;
        dr = dc;
        dc = -old;
    }
}
