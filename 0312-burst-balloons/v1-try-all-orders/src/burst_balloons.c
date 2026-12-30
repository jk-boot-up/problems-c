#include "burst_balloons.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_coins(const int *nums, int n) {
    int most = 0;
    int *rest = xmalloc((size_t)n * sizeof *rest);
    for (int i = 0; i < n; i++) { /* burst balloon i first */
        int coins = nums[i] * (i > 0 ? nums[i - 1] : 1) * (i + 1 < n ? nums[i + 1] : 1);
        int left = 0;
        for (int j = 0; j < n; j++) {
            if (j != i) rest[left++] = nums[j];
        }
        most = imax(most, coins + max_coins(rest, left));
    }
    free(rest);
    return most;
}
