#include "largest_cake_piece.h"

#include <stdlib.h>

#include "util.h"

/* Returns the largest distance between neighbouring cuts or edges. */
static int widest(int size, const int *cuts, int n) {
    int *sorted = copy_ints(cuts, n), before = 0, best = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        best = imax(best, sorted[i] - before);
        before = sorted[i];
    }
    free(sorted);
    return imax(best, size - before);
}

int max_area(int h, int w, const int *horizontal_cuts, int m, const int *vertical_cuts, int n) {
    return (int)((long long)widest(h, horizontal_cuts, m) * widest(w, vertical_cuts, n) % 1000000007);
}
