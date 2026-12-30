#include "combination_sum.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec2 combination_sum(const int *candidates, int n, int target) {
    int *sorted = copy_ints(candidates, n);
    sort_ints(sorted, n);
    Vec2 *ways = xcalloc((size_t)target + 1, sizeof *ways); /* ways[s] holds the combinations with sum s */
    vec2_push(&ways[0], (Vec){0});
    for (int i = 0; i < n; i++) {
        for (int s = sorted[i]; s <= target; s++) {
            const Vec2 *smaller = &ways[s - sorted[i]];
            for (int k = 0; k < smaller->len; k++) {
                Vec longer = vec_copy(smaller->data[k].data, smaller->data[k].len);
                vec_push(&longer, sorted[i]);
                vec2_push(&ways[s], longer);
            }
        }
    }
    Vec2 result = ways[target];
    for (int s = 0; s < target; s++) vec2_free(&ways[s]);
    free(ways);
    free(sorted);
    return result;
}
