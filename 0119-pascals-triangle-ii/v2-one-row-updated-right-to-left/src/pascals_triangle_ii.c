#include "pascals_triangle_ii.h"

#include "vec.h"

Vec get_row(int row_index) {
    Vec row = {0};
    vec_push(&row, 1);
    for (int i = 1; i <= row_index; i++) {
        vec_push(&row, 1);
        for (int j = i - 1; j >= 1; j--) row.data[j] += row.data[j - 1];
    }
    return row;
}
