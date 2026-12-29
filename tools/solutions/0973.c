//// h
/* Returns the k points nearest to (0, 0), in any order. The points may be put in another order. The caller frees the result. */
Vec2 k_closest(int (*points)[2], int n, int k);
//// v1
static int by_distance(const void *a, const void *b) {
    const int *p = a, *q = b;
    int x = p[0] * p[0] + p[1] * p[1], y = q[0] * q[0] + q[1] * q[1];
    return (x > y) - (x < y);
}

Vec2 k_closest(int (*points)[2], int n, int k) {
    qsort(points, (size_t)n, sizeof *points, by_distance);
    Vec2 out = {0};
    for (int i = 0; i < k; i++) vec2_push(&out, vec_copy(points[i], 2));
    return out;
}
//// v2
Vec2 k_closest(int (*points)[2], int n, int k) {
    Heap heap = {0}; /* negated distance -> index, so the farthest of the k points is on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, -(points[i][0] * points[i][0] + points[i][1] * points[i][1]), 0, i);
        if (heap.len > k) heap_pop(&heap);
    }
    Vec2 out = {0};
    while (heap.len > 0) vec2_push(&out, vec_copy(points[heap_pop(&heap).value], 2));
    heap_free(&heap);
    return out;
}
//// v3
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
//// test
TEST(examples) {
    int one[][2] = {{1, 3}, {-2, 2}}, two[][2] = {{3, 3}, {5, -1}, {-2, 4}};
    CHECK_VEC2("[[-2,2]]", k_closest(one, 2, 1));
    CHECK_VEC2_ANY("[[-2,4],[3,3]]", k_closest(two, 3, 2));
}
