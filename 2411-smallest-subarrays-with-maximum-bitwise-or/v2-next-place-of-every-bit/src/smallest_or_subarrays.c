#include "smallest_or_subarrays.h"

#include "util.h"

void smallest_subarrays(const int *nums, int n, int *out) {
    int next[30] = {0}; /* the closest index from i on with each bit */
    for (int i = n - 1; i >= 0; i--) {
        int end = i;
        for (int b = 0; b < 30; b++) {
            if ((nums[i] >> b & 1) == 1) next[b] = i;
            end = imax(end, next[b]);
        }
        out[i] = end - i + 1;
    }
}
