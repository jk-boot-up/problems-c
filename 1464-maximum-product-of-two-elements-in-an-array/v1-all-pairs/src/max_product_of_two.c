#include "max_product_of_two.h"

#include "util.h"

int max_product(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) best = imax(best, (nums[i] - 1) * (nums[j] - 1));
    }
    return best;
}
