#include "minimum_start_value.h"

#include <stdbool.h>

int min_start_value(const int *nums, int n) {
    for (int start = 1;; start++) {
        int sum = start;
        bool ok = true;
        for (int i = 0; i < n; i++) {
            sum += nums[i];
            ok &= sum >= 1;
        }
        if (ok) return start;
    }
}
