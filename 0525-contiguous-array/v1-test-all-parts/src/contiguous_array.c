#include "contiguous_array.h"

#include "util.h"

int find_max_length(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int balance = 0;
        for (int end = start; end < n; end++) {
            balance += nums[end] == 1 ? 1 : -1;
            if (balance == 0) best = imax(best, end - start + 1);
        }
    }
    return best;
}
