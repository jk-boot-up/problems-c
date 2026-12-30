#include "predict_the_winner.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

bool predict_the_winner(const int *nums, int n) {
    int *lead = xmalloc((size_t)n * sizeof *lead); /* lead[j]: best difference for the numbers i to j */
    for (int i = n - 1; i >= 0; i--) {
        lead[i] = nums[i];
        for (int j = i + 1; j < n; j++) lead[j] = imax(nums[i] - lead[j], nums[j] - lead[j - 1]);
    }
    bool wins = lead[n - 1] >= 0;
    free(lead);
    return wins;
}
