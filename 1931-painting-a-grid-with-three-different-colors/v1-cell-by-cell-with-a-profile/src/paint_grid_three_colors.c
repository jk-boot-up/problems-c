#include "paint_grid_three_colors.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

#define MOD 1000000007

int color_the_grid(int m, int n) {
    int size = 1;
    for (int i = 0; i < m; i++) size *= 3;
    long long *ways = xcalloc((size_t)size, sizeof *ways); /* index: the last m colors in base 3, the newest digit last */
    long long *next = xmalloc((size_t)size * sizeof *next), total = 0;
    ways[0] = 1;
    for (int cell = 0; cell < m * n; cell++) {
        memset(next, 0, (size_t)size * sizeof *next);
        for (int p = 0; p < size; p++) {
            int above = p % 3, left = p / (size / 3);
            for (int color = 0; color < 3; color++) {
                if ((cell % m > 0 && color == above) || (cell >= m && color == left)) continue;
                int q = p % (size / 3) * 3 + color;
                next[q] = (next[q] + ways[p]) % MOD;
            }
        }
        long long *t = ways;
        ways = next;
        next = t;
    }
    for (int p = 0; p < size; p++) total += ways[p];
    free(ways);
    free(next);
    return (int)(total % MOD);
}
