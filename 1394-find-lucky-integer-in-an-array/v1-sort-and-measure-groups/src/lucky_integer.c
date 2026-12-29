#include "lucky_integer.h"

#include <stdlib.h>

#include "util.h"

int find_lucky(const int *arr, int n) {
    int *sorted = copy_ints(arr, n), lucky = -1;
    sort_ints(sorted, n);
    for (int end = n - 1, start; end >= 0 && lucky < 0; end = start) {
        for (start = end; start >= 0 && sorted[start] == sorted[end];) start--;
        if (end - start == sorted[end]) lucky = sorted[end];
    }
    free(sorted);
    return lucky;
}
