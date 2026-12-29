#include "unique_subarray_sum.h"

#include <stdbool.h>

#include "util.h"

int max_sum(const int *nums, int n) {
    bool used[101] = {false};
    int sum = 0, largest = nums[0];
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        largest = imax(largest, x);
        if (x <= 0 || used[x]) continue;
        used[x] = true;
        sum += x;
    }
    return largest > 0 ? sum : largest;
}
