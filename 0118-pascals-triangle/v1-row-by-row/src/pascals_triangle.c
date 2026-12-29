#include "pascals_triangle.h"

#include <stdlib.h>

#include "vec.h"

Vec2 generate(int num_rows) {
    Vec2 rows = {0};
    for (int i = 0; i < num_rows; i++) {
        Vec row = {0};
        for (int j = 0; j <= i; j++) {
            const int *above = i > 0 ? rows.data[i - 1].data : NULL;
            vec_push(&row, j == 0 || j == i ? 1 : above[j - 1] + above[j]);
        }
        vec2_push(&rows, row);
    }
    return rows;
}
