#include "longest_continuous_increasing.h"

#include "util.h"

int find_length_of_lcis(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int end = start + 1;
        while (end < n && nums[end] > nums[end - 1]) end++;
        best = imax(best, end - start);
    }
    return best;
}
