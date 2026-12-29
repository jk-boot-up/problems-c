//// h
/* Returns row row_index (from 0 on) of Pascal's triangle. */
Vec get_row(int row_index);
//// v1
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
//// v2
Vec get_row(int row_index) {
    Vec row = {0};
    vec_push(&row, 1);
    for (int i = 1; i <= row_index; i++) {
        vec_push(&row, 1);
        for (int j = i - 1; j >= 1; j--) row.data[j] += row.data[j - 1];
    }
    return row;
}
//// v3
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
//// test
TEST(examples) {
    CHECK_VEC("[1,3,3,1]", get_row(3));
    CHECK_VEC("[1]", get_row(0));
    CHECK_VEC("[1,1]", get_row(1));
    Vec row = get_row(33);
    CHECK_INT(1166803110, row.data[16]);
    vec_free(&row);
}
