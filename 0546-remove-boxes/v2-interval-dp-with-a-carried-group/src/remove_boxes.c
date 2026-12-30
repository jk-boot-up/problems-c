#include "remove_boxes.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Most points for the boxes l to r with k more boxes of the color of box l directly in front of them. */
static int solve(const int *boxes, int n, int (*memo)[n][n], int l, int r, int k) {
    if (l > r) return 0;
    int *known = &memo[l][r][k];
    if (*known > 0) return *known;
    while (l < r && boxes[l + 1] == boxes[l]) { /* equal neighbours always go together */
        l++;
        k++;
    }
    int points = (k + 1) * (k + 1) + solve(boxes, n, memo, l + 1, r, 0);
    for (int m = l + 1; m <= r; m++) {
        if (boxes[m] != boxes[l]) continue;
        points = imax(points, solve(boxes, n, memo, l + 1, m - 1, 0) + solve(boxes, n, memo, m, r, k + 1));
    }
    return *known = points;
}

int remove_boxes(const int *boxes, int n) {
    int (*memo)[n][n] = xcalloc((size_t)n, sizeof *memo);
    int result = solve(boxes, n, memo, 0, n - 1, 0);
    free(memo);
    return result;
}
