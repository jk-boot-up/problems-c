#include "sort_an_array.h"

#include <stdbool.h>

#include "util.h"

static void sift_down(int *a, int i, int n) {
    while (true) {
        int largest = i, l = 2 * i + 1, r = l + 1;
        if (l < n && a[l] > a[largest]) largest = l;
        if (r < n && a[r] > a[largest]) largest = r;
        if (largest == i) return;
        swap_int(&a[i], &a[largest]);
        i = largest;
    }
}

void sort_array(int *nums, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(nums, i, n);
    for (int end = n - 1; end > 0; end--) {
        swap_int(&nums[0], &nums[end]);
        sift_down(nums, 0, end);
    }
}
