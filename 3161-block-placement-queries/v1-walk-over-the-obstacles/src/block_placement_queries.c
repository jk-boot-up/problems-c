#include "block_placement_queries.h"

#include <stdbool.h>

#include "util.h"
#include "vec.h"

int get_results(int (*queries)[3], int q, bool *out) {
    Vec obstacles = {0}; /* sorted */
    int answers = 0;
    for (int i = 0; i < q; i++) {
        int x = queries[i][1], last = 0;
        if (queries[i][0] == 1) {
            vec_push(&obstacles, x);
            for (int k = obstacles.len - 1; k > 0 && obstacles.data[k - 1] > x; k--) {
                swap_int(&obstacles.data[k], &obstacles.data[k - 1]);
            }
            continue;
        }
        bool fits = false;
        for (int k = 0; k < obstacles.len && obstacles.data[k] <= x; k++) {
            fits |= obstacles.data[k] - last >= queries[i][2];
            last = obstacles.data[k];
        }
        out[answers++] = fits || x - last >= queries[i][2];
    }
    vec_free(&obstacles);
    return answers;
}
