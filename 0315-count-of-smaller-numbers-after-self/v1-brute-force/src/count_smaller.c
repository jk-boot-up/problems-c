#include "count_smaller.h"

void count_smaller(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = i + 1; j < n; j++) out[i] += nums[j] < nums[i];
    }
}
