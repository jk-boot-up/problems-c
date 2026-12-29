//// h
/*
 * Both lists of closed intervals are sorted and disjoint. Returns the intervals that both have in common. The caller frees
 * them.
 */
Vec2 interval_intersection(int (*first_list)[2], int m, int (*second_list)[2], int n);
//// v1
Vec2 interval_intersection(int (*first_list)[2], int m, int (*second_list)[2], int n) {
    Vec2 out = {0};
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int start = imax(first_list[i][0], second_list[j][0]), end = imin(first_list[i][1], second_list[j][1]);
            if (start <= end) vec2_push(&out, vec_copy((int[]){start, end}, 2));
        }
    }
    return out;
}
//// v2
Vec2 interval_intersection(int (*first_list)[2], int m, int (*second_list)[2], int n) {
    Vec2 out = {0};
    for (int i = 0, j = 0; i < m && j < n;) {
        int start = imax(first_list[i][0], second_list[j][0]), end = imin(first_list[i][1], second_list[j][1]);
        if (start <= end) vec2_push(&out, vec_copy((int[]){start, end}, 2));
        if (first_list[i][1] < second_list[j][1]) i++; else j++;
    }
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC2("[[1,2],[5,5],[8,10],[15,23],[24,24],[25,25]]",
               interval_intersection(ROWS(2, {0, 2}, {5, 10}, {13, 23}, {24, 25}), ROWS(2, {1, 5}, {8, 12}, {15, 24}, {25, 26})));
    CHECK_VEC2("[]", interval_intersection(ROWS(2, {1, 3}, {5, 9}), NULL, 0));
    CHECK_VEC2("[[3,5],[9,10]]", interval_intersection(ROWS(2, {1, 20}), ROWS(2, {3, 5}, {9, 10})));
}
