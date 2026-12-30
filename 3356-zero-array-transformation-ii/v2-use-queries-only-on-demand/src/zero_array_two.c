#include "zero_array_two.h"

#include <stdlib.h>

#include "alloc.h"

int min_zero_array(const int *nums, int n, int (*queries)[3], int q) {
    long long *change = xcalloc((size_t)n + 1, sizeof *change), active = 0;
    int used = 0;
    for (int i = 0; i < n && used >= 0; i++) {
        active += change[i];
        while (active < nums[i]) {
            if (used == q) {
                used = -1;
                break;
            }
            const int *query = queries[used++];
            if (query[1] < i) continue;
            if (query[0] <= i) active += query[2]; else change[query[0]] += query[2];
            change[query[1] + 1] -= query[2];
        }
    }
    free(change);
    return used;
}
