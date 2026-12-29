#include "array_nesting.h"

#include "util.h"

int array_nesting(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int length = 1;
        for (int i = nums[start]; i != start; i = nums[i]) length++;
        best = imax(best, length);
    }
    return best;
}
