#include "four_sum.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

Vec2 four_sum(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    Vec2 out = {0};
    for (int i = 0; i < n - 3; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        for (int j = i + 1; j < n - 2; j++) {
            if (j > i + 1 && a[j] == a[j - 1]) continue;
            int l = j + 1, r = n - 1;
            while (l < r) {
                long long sum = (long long)a[i] + a[j] + a[l] + a[r];
                if (sum < target) {
                    l++;
                } else if (sum > target) {
                    r--;
                } else {
                    vec2_push(&out, vec_copy((int[]){a[i], a[j], a[l], a[r]}, 4));
                    while (l < r && a[l] == a[l + 1]) l++;
                    while (l < r && a[r] == a[r - 1]) r--;
                    l++;
                    r--;
                }
            }
        }
    }
    free(a);
    return out;
}
