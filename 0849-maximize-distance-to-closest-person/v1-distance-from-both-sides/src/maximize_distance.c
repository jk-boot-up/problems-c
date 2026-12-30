#include "maximize_distance.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_dist_to_closest(const int *seats, int n) {
    int *left = xmalloc((size_t)n * sizeof *left), right = n, best = 0; /* distance to the next person on each side */
    for (int i = 0; i < n; i++) left[i] = seats[i] == 1 ? 0 : i == 0 ? n : left[i - 1] + 1;
    for (int i = n - 1; i >= 0; i--) {
        right = seats[i] == 1 ? 0 : right + 1;
        best = imax(best, imin(left[i], right));
    }
    free(left);
    return best;
}
