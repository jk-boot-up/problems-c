#include "candy.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int candy(const int *ratings, int n) {
    int *candies = xmalloc((size_t)n * sizeof *candies);
    for (int i = 0; i < n; i++) {
        candies[i] = i > 0 && ratings[i] > ratings[i - 1] ? candies[i - 1] + 1 : 1;
    }
    int sum = candies[n - 1];
    for (int i = n - 2; i >= 0; i--) {
        if (ratings[i] > ratings[i + 1]) {
            candies[i] = imax(candies[i], candies[i + 1] + 1);
        }
        sum += candies[i];
    }
    free(candies);
    return sum;
}
