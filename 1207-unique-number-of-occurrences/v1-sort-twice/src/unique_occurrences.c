#include "unique_occurrences.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

bool unique_occurrences(const int *arr, int n) {
    int *a = copy_ints(arr, n), *counts = xcalloc((size_t)n, sizeof *counts);
    sort_ints(a, n);
    int groups = 0;
    for (int i = 0; i < n; i++) {
        if (i == 0 || a[i] != a[i - 1]) groups++;
        counts[groups - 1]++;
    }
    sort_ints(counts, groups);
    bool unique = true;
    for (int i = 1; i < groups && unique; i++) unique = counts[i] != counts[i - 1];
    free(a);
    free(counts);
    return unique;
}
