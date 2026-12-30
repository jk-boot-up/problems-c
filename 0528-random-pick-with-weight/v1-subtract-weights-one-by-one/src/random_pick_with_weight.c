#include "random_pick_with_weight.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct WeightedPicker {
    int total;
    int *weights;
};

WeightedPicker *weighted_picker_create(const int *weights, int n) {
    WeightedPicker *picker = xmalloc(sizeof *picker);
    picker->total = 0;
    picker->weights = copy_ints(weights, n);
    for (int i = 0; i < n; i++) picker->total += weights[i];
    return picker;
}

int weighted_picker_pick(const WeightedPicker *picker) {
    int r = rand() % picker->total, i = 0;
    while (r >= picker->weights[i]) r -= picker->weights[i++];
    return i;
}

void weighted_picker_free(WeightedPicker *picker) {
    free(picker->weights);
    free(picker);
}
