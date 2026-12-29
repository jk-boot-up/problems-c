#include "sort_array_by_parity.h"

#include <stdlib.h>

#include "util.h"

void sort_array_by_parity(int *nums, int n) {
    int *old = copy_ints(nums, n), k = 0;
    for (int parity = 0; parity < 2; parity++) {
        for (int i = 0; i < n; i++) {
            if (old[i] % 2 == parity) nums[k++] = old[i];
        }
    }
    free(old);
}
