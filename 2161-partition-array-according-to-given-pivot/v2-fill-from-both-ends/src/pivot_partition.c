#include "pivot_partition.h"

void pivot_array(const int *nums, int n, int pivot, int *out) {
    int front = 0, back = n - 1;
    for (int i = 0, j = n - 1; i < n; i++, j--) {
        if (nums[i] < pivot) out[front++] = nums[i];
        if (nums[j] > pivot) out[back--] = nums[j];
    }
    while (front <= back) out[front++] = pivot;
}
