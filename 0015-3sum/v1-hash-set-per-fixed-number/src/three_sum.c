#include "three_sum.h"

#include <stdio.h>
#include <stdlib.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

Vec2 three_sum(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    StrMap found = {0};
    for (int i = 0; i < n - 2; i++) {
        HashMap seen = {0};
        for (int j = i + 1; j < n; j++) {
            int need = -a[i] - a[j];
            if (map_has(&seen, need)) {
                char key[40];
                snprintf(key, sizeof key, "%d,%d,%d", a[i], need, a[j]);
                if (smap_add(&found, key)) vec2_push(&out, vec_copy((int[]){a[i], need, a[j]}, 3));
            }
            map_add(&seen, a[j]);
        }
        map_free(&seen);
    }
    smap_free(&found);
    free(a);
    return out;
}
