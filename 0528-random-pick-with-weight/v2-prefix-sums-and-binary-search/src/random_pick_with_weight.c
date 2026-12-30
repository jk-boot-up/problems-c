#include "random_pick_with_weight.h"

#include <stdlib.h>

#include "alloc.h"

struct WeightedPicker {
    int n;
    int prefix[]; /* prefix[i] = sum of the weights 0 to i */
};

WeightedPicker *weighted_picker_create(const int *weights, int n) {
    WeightedPicker *picker = xmalloc(sizeof *picker + (size_t)n * sizeof picker->prefix[0]);
    picker->n = n;
    int sum = 0;
    for (int i = 0; i < n; i++) picker->prefix[i] = sum += weights[i];
    return picker;
}

int weighted_picker_pick(const WeightedPicker *picker) {
    int dart = rand() % picker->prefix[picker->n - 1] + 1, lo = 0, hi = picker->n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (picker->prefix[mid] < dart) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void weighted_picker_free(WeightedPicker *picker) { free(picker); }
