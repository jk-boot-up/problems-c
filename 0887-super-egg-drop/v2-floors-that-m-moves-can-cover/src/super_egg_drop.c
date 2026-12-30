#include "super_egg_drop.h"

#include <stdlib.h>

#include "alloc.h"

int super_egg_drop(int k, int n) {
    int *floors = xcalloc((size_t)k + 1, sizeof *floors), moves = 0; /* floors that can be covered with e eggs */
    for (; floors[k] < n; moves++) {
        for (int e = k; e > 0; e--) floors[e] += floors[e - 1] + 1;
    }
    free(floors);
    return moves;
}
