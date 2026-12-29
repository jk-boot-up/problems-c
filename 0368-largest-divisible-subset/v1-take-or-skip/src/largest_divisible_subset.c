#include "largest_divisible_subset.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

static void choose(const int *nums, int n, Vec *chain, Vec *best) {
    if (chain->len > best->len) {
        vec_free(best);
        *best = vec_copy(chain->data, chain->len);
    }
    if (n == 0 || chain->len + n <= best->len) return;
    if (chain->len == 0 || nums[0] % vec_top(chain) == 0) {
        vec_push(chain, nums[0]);
        choose(nums + 1, n - 1, chain, best);
        vec_pop(chain);
    }
    choose(nums + 1, n - 1, chain, best);
}

Vec largest_divisible_subset(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    Vec chain = {0}, best = {0};
    sort_ints(sorted, n);
    choose(sorted, n, &chain, &best);
    vec_free(&chain);
    free(sorted);
    return best;
}
