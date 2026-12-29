#include "find_peak_element.h"

int find_peak_element(const int *nums, int n) {
    for (int i = 0; i + 1 < n; i++) {
        if (nums[i] > nums[i + 1]) return i;
    }
    return n - 1;
}
