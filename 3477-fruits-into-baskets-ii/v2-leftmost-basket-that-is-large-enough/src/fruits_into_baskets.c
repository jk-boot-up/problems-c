#include "fruits_into_baskets.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int num_of_unplaced_fruits(const int *fruits, const int *baskets, int n) {
    int size = 1, unplaced = 0;
    while (size < n) size *= 2;
    int *max = xcalloc(2 * (size_t)size, sizeof *max); /* segment tree: the root is 1, the leaves begin at size */
    memcpy(max + size, baskets, (size_t)n * sizeof *max);
    for (int i = size - 1; i > 0; i--) max[i] = imax(max[2 * i], max[2 * i + 1]);
    for (int f = 0; f < n; f++) {
        if (max[1] < fruits[f]) {
            unplaced++;
            continue;
        }
        int node = 1;
        while (node < size) node = max[2 * node] >= fruits[f] ? 2 * node : 2 * node + 1;
        max[node] = 0;
        while ((node /= 2) > 0) max[node] = imax(max[2 * node], max[2 * node + 1]);
    }
    free(max);
    return unplaced;
}
