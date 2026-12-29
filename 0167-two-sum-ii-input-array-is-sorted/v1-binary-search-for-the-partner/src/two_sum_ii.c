#include "two_sum_ii.h"

void two_sum(const int *numbers, int n, int target, int out[2]) {
    for (int i = 0; i < n; i++) {
        int want = target - numbers[i], lo = i + 1, hi = n - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (numbers[mid] == want) {
                out[0] = i + 1;
                out[1] = mid + 1;
                return;
            }
            if (numbers[mid] < want) lo = mid + 1; else hi = mid - 1;
        }
    }
}
