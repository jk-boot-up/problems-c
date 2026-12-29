#include "remove_duplicates_ii.h"

int remove_duplicates(int *nums, int n) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (k < 2 || nums[i] != nums[k - 2]) {
            nums[k++] = nums[i];
        }
    }
    return k;
}
