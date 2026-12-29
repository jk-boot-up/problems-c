#include "four_sum.h"

#include <stdio.h>
#include <stdlib.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

Vec2 four_sum(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    StrMap seen = {0}; /* the groups found, as text */
    Vec2 out = {0};
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                for (int l = k + 1; l < n; l++) {
                    if ((long long)a[i] + a[j] + a[k] + a[l] != target) continue;
                    char key[50];
                    snprintf(key, sizeof key, "%d,%d,%d,%d", a[i], a[j], a[k], a[l]);
                    if (smap_add(&seen, key)) vec2_push(&out, vec_copy((int[]){a[i], a[j], a[k], a[l]}, 4));
                }
            }
        }
    }
    smap_free(&seen);
    free(a);
    return out;
}
