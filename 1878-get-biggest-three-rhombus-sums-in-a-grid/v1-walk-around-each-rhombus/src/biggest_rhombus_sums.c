#include "biggest_rhombus_sums.h"

#include "util.h"
#include "vec.h"

/* Adds the sum to the up to three largest different ones. */
static void add(Vec *best, int sum) {
    int at = 0;
    while (at < best->len && best->data[at] > sum) at++;
    if (at == 3 || (at < best->len && best->data[at] == sum)) return;
    if (best->len < 3) vec_push(best, 0);
    for (int i = best->len - 1; i > at; i--) best->data[i] = best->data[i - 1];
    best->data[at] = sum;
}

Vec get_biggest_three(int m, int n, int grid[m][n]) {
    Vec best = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            for (int s = 0; s <= imin(imin(r, m - 1 - r), imin(c, n - 1 - c)); s++) {
                int sum = s == 0 ? grid[r][c] : 0;
                for (int i = 0; i < s; i++) {
                    sum += grid[r - s + i][c + i] + grid[r + i][c + s - i] + grid[r + s - i][c - i] + grid[r - i][c - s + i];
                }
                add(&best, sum);
            }
        }
    }
    return best;
}
