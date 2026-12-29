#include "smaller_than_current.h"

void smaller_numbers_than_current(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 0; j < n; j++) out[i] += nums[j] < nums[i];
    }
}
