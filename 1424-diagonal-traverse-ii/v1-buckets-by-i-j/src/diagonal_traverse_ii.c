#include "diagonal_traverse_ii.h"

#include "vec.h"

Vec find_diagonal_order(const Vec *rows, int m) {
    Vec2 buckets = {0}; /* one list per diagonal i + j */
    for (int i = m - 1; i >= 0; i--) {
        for (int j = 0; j < rows[i].len; j++) {
            while (buckets.len <= i + j) vec2_push(&buckets, (Vec){0});
            vec_push(&buckets.data[i + j], rows[i].data[j]);
        }
    }
    Vec out = {0};
    for (int d = 0; d < buckets.len; d++) {
        for (int k = 0; k < buckets.data[d].len; k++) vec_push(&out, buckets.data[d].data[k]);
    }
    vec2_free(&buckets);
    return out;
}
