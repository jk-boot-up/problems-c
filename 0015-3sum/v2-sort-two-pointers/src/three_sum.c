#include "three_sum.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

Vec2 three_sum(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    for (int i = 0; i < n - 2 && a[i] <= 0; i++) {
        if (i > 0 && a[i] == a[i - 1]) {
            continue;
        }
        int l = i + 1, r = n - 1;
        while (l < r) {
            int sum = a[i] + a[l] + a[r];
            if (sum < 0) {
                l++;
            } else if (sum > 0) {
                r--;
            } else {
                vec2_push(&out, vec_copy((int[]){a[i], a[l], a[r]}, 3));
                while (l < r && a[l] == a[l + 1]) l++;
                while (l < r && a[r] == a[r - 1]) r--;
                l++;
                r--;
            }
        }
    }
    free(a);
    return out;
}
