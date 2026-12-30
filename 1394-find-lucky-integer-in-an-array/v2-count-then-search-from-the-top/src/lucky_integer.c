#include "lucky_integer.h"

#include <stdlib.h>

#include "alloc.h"

int find_lucky(const int *arr, int n) {
    int *count = xcalloc((size_t)n + 1, sizeof *count), lucky = n;
    for (int i = 0; i < n; i++) {
        if (arr[i] <= n) count[arr[i]]++; /* larger numbers cannot be lucky */
    }
    while (lucky > 0 && count[lucky] != lucky) lucky--;
    free(count);
    return lucky > 0 ? lucky : -1;
}
