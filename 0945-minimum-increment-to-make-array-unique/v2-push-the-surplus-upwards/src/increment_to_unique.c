#include "increment_to_unique.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_increment_for_unique(const int *nums, int n) {
    int max = 0, carried = 0, moves = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int x = 0; x <= max; x++) {
        carried = imax(0, carried + count[x] - 1);
        moves += carried;
    }
    free(count);
    return moves + carried * (carried - 1) / 2;
}
