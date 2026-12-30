#include "candy.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int candy(const int *ratings, int n) {
    int *candies = xmalloc((size_t)n * sizeof *candies);
    for (int i = 0; i < n; i++) candies[i] = 1;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < n; i++) {
            int need = 1;
            if (i > 0 && ratings[i] > ratings[i - 1]) need = candies[i - 1] + 1;
            if (i + 1 < n && ratings[i] > ratings[i + 1]) need = imax(need, candies[i + 1] + 1);
            if (candies[i] < need) {
                candies[i] = need;
                changed = true;
            }
        }
    }
    int sum = 0;
    for (int i = 0; i < n; i++) sum += candies[i];
    free(candies);
    return sum;
}
