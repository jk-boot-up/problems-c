#include "magnetic_force.h"

#include <stdlib.h>

#include "util.h"

int max_distance(const int *position, int n, int m) {
    int *sorted = copy_ints(position, n);
    sort_ints(sorted, n);
    for (int d = (sorted[n - 1] - sorted[0]) / (m - 1);; d--) {
        int placed = 1, last = sorted[0];
        for (int i = 1; i < n; i++) {
            if (sorted[i] - last < d) continue;
            placed++;
            last = sorted[i];
        }
        if (placed < m) continue;
        free(sorted);
        return d;
    }
}
