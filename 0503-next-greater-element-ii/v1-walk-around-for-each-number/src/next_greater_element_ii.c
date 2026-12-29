#include "next_greater_element_ii.h"

void next_greater_elements(const int *nums, int n, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = -1;
        for (int step = 1; step < n; step++) {
            int next = nums[(i + step) % n];
            if (next > nums[i]) {
                out[i] = next;
                break;
            }
        }
    }
}
