#include "fruits_into_baskets.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int num_of_unplaced_fruits(const int *fruits, const int *baskets, int n) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int unplaced = 0;
    for (int f = 0; f < n; f++) {
        int b = 0;
        while (b < n && (used[b] || baskets[b] < fruits[f])) b++;
        if (b == n) unplaced++; else used[b] = true;
    }
    free(used);
    return unplaced;
}
