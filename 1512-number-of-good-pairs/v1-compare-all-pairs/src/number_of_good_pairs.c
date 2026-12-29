#include "number_of_good_pairs.h"

int num_identical_pairs(const int *nums, int n) {
    int pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) pairs += nums[i] == nums[j];
    }
    return pairs;
}
