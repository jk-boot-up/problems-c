#include "k_closest_points.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

static int distance(const int *p) {
    return p[0] * p[0] + p[1] * p[1];
}

static void swap(int (*a)[2], int i, int j) {
    swap_int(&a[i][0], &a[j][0]);
    swap_int(&a[i][1], &a[j][1]);
}

Vec2 k_closest(int (*points)[2], int n, int k) {
    int left = 0, right = n - 1;
    while (left < right) {
        swap(points, left + rand() % (right - left + 1), right);
        int pivot = distance(points[right]), next = left;
        for (int i = left; i < right; i++) {
            if (distance(points[i]) < pivot) swap(points, i, next++);
        }
        swap(points, next, right);
        if (next == k) break;
        if (next < k) left = next + 1;
        else right = next - 1;
    }
    Vec2 out = {0};
    for (int i = 0; i < k; i++) vec2_push(&out, vec_copy(points[i], 2));
    return out;
}
