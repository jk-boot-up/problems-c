#include "pair_removal.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

int minimum_pair_removal(const int *nums, int n) {
    int *list = copy_ints(nums, n), size = n;
    while (true) {
        bool sorted = true;
        int best = 0;
        for (int i = 0; i + 1 < size; i++) {
            sorted &= list[i] <= list[i + 1];
            if (list[i] + list[i + 1] < list[best] + list[best + 1]) best = i;
        }
        if (sorted) break;
        list[best] += list[best + 1];
        size--;
        memmove(list + best + 1, list + best + 2, (size_t)(size - best - 1) * sizeof *list);
    }
    free(list);
    return n - size;
}
