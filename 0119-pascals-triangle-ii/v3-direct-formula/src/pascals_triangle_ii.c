#include "pascals_triangle_ii.h"

#include "vec.h"

Vec get_row(int row_index) {
    Vec row = {0};
    long long value = 1;
    vec_push(&row, 1);
    for (int c = 1; c <= row_index; c++) {
        value = value * (row_index - c + 1) / c;
        vec_push(&row, (int)value);
    }
    return row;
}
