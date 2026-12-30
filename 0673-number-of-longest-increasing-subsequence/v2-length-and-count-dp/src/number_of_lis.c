#include "number_of_lis.h"

#include <stdlib.h>

#include "alloc.h"

int find_number_of_lis(const int *nums, int n) {
    size_t size = (size_t)n * sizeof(int);
    int *length = xmalloc(size), *count = xmalloc(size), best = 0, total = 0; /* of those that end at i */
    for (int i = 0; i < n; i++) {
        length[i] = count[i] = 1;
        for (int j = 0; j < i; j++) {
            if (nums[j] >= nums[i]) continue;
            if (length[j] + 1 > length[i]) {
                length[i] = length[j] + 1;
                count[i] = count[j];
            } else if (length[j] + 1 == length[i]) {
                count[i] += count[j];
            }
        }
        if (length[i] > best) {
            best = length[i];
            total = 0;
        }
        if (length[i] == best) total += count[i];
    }
    free(length);
    free(count);
    return total;
}
