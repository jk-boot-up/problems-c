//// h
/*
 * Each building is {left, right, height}; the buildings are sorted by left. Returns the points {x, height} at which the
 * height of the skyline changes, from left to right.
 */
Vec2 get_skyline(int (*buildings)[3], int n);
//// v1
Vec2 get_skyline(int (*buildings)[3], int n) {
    int *xs = xmalloc((size_t)(2 * n) * sizeof *xs);
    for (int i = 0; i < n; i++) {
        xs[2 * i] = buildings[i][0];
        xs[2 * i + 1] = buildings[i][1];
    }
    sort_ints(xs, 2 * n);
    Vec2 out = {0};
    for (int k = 0; k < 2 * n; k++) {
        int x = xs[k], height = 0;
        for (int i = 0; i < n; i++) {
            if (buildings[i][0] <= x && x < buildings[i][1]) height = imax(height, buildings[i][2]);
        }
        if (out.len == 0 || out.data[out.len - 1].data[1] != height) vec2_push(&out, vec_copy((int[]){x, height}, 2));
    }
    free(xs);
    return out;
}
//// v2
Vec2 get_skyline(int (*buildings)[3], int n) {
    int *xs = xmalloc((size_t)(2 * n) * sizeof *xs);
    for (int i = 0; i < n; i++) {
        xs[2 * i] = buildings[i][0];
        xs[2 * i + 1] = buildings[i][1];
    }
    sort_ints(xs, 2 * n);
    Vec2 out = {0};
    Heap heap = {0}; /* the highest building on top, together with its right end */
    int next = 0;
    for (int k = 0; k < 2 * n; k++) {
        int x = xs[k];
        for (; next < n && buildings[next][0] <= x; next++) heap_push(&heap, -buildings[next][2], 0, buildings[next][1]);
        while (heap.len > 0 && heap_top(&heap).value <= x) heap_pop(&heap);
        int height = heap.len == 0 ? 0 : (int)-heap_top(&heap).key;
        if (out.len == 0 || out.data[out.len - 1].data[1] != height) vec2_push(&out, vec_copy((int[]){x, height}, 2));
    }
    heap_free(&heap);
    free(xs);
    return out;
}
//// test
TEST(examples) {
    CHECK_VEC2("[[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]",
               get_skyline(ROWS(3, {2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8})));
    CHECK_VEC2("[[0,3],[5,0]]", get_skyline(ROWS(3, {0, 2, 3}, {2, 5, 3})));
}

TEST(nested) {
    CHECK_VEC2("[[1,5],[10,0]]", get_skyline(ROWS(3, {1, 10, 5}, {2, 3, 4})));
    CHECK_VEC2("[[1,3],[2,0]]", get_skyline(ROWS(3, {1, 2, 1}, {1, 2, 2}, {1, 2, 3})));
}
