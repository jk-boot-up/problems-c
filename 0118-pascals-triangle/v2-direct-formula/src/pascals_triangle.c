#include "pascals_triangle.h"

#include "vec.h"

Vec2 generate(int num_rows) {
    Vec2 triangle = {0};
    for (int n = 0; n < num_rows; n++) {
        Vec row = {0};
        long long value = 1;
        vec_push(&row, 1);
        for (int k = 1; k <= n; k++) {
            value = value * (n - k + 1) / k;
            vec_push(&row, (int)value);
        }
        vec2_push(&triangle, row);
    }
    return triangle;
}
