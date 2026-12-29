#include "sorted_and_rotated.h"

#include <stdbool.h>

bool check(const int *nums, int n) {
    for (int start = 0; start < n; start++) {
        int i = 1;
        while (i < n && nums[(start + i - 1) % n] <= nums[(start + i) % n]) i++;
        if (i == n) return true;
    }
    return false;
}
