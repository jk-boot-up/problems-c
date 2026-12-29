#include "even_partitions.h"

int count_partitions(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i < n - 1; i++) {
        int difference = 0;
        for (int j = 0; j < n; j++) difference += j <= i ? nums[j] : -nums[j];
        count += difference % 2 == 0;
    }
    return count;
}
