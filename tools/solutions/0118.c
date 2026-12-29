//// h
/* Returns the first num_rows rows of Pascal's triangle. The caller frees them. */
Vec2 generate(int num_rows);
//// v1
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
//// v2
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
//// test
TEST(five) {
    CHECK_VEC2("[[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]", generate(5));
}

TEST(one) {
    CHECK_VEC2("[[1]]", generate(1));
}
