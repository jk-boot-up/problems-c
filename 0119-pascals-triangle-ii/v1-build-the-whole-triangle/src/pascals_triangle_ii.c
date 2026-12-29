#include "pascals_triangle_ii.h"

#include "vec.h"

Vec get_row(int row_index) {
    Vec2 rows = {0};
    for (int r = 0; r <= row_index; r++) {
        Vec row = {0};
        for (int c = 0; c <= r; c++) {
            vec_push(&row, c == 0 || c == r ? 1 : rows.data[r - 1].data[c - 1] + rows.data[r - 1].data[c]);
        }
        vec2_push(&rows, row);
    }
    Vec last = rows.data[--rows.len]; /* is not released with the others */
    vec2_free(&rows);
    return last;
}
