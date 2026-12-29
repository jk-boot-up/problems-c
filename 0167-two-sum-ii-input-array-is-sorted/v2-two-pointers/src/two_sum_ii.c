#include "two_sum_ii.h"

void two_sum(const int *numbers, int n, int target, int out[2]) {
    int l = 0, r = n - 1;
    while (l < r && numbers[l] + numbers[r] != target) {
        if (numbers[l] + numbers[r] < target) {
            l++;
        } else {
            r--;
        }
    }
    out[0] = l + 1;
    out[1] = r + 1;
}
