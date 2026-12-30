//// h
/* The m rows can have different lengths. Returns all numbers along the diagonals, each from the bottom left to the top right. */
Vec find_diagonal_order(const Vec *rows, int m);
//// v1
Vec find_diagonal_order(const Vec *rows, int m) {
    Vec2 buckets = {0}; /* one list per diagonal i + j */
    for (int i = m - 1; i >= 0; i--) {
        for (int j = 0; j < rows[i].len; j++) {
            while (buckets.len <= i + j) vec2_push(&buckets, (Vec){0});
            vec_push(&buckets.data[i + j], rows[i].data[j]);
        }
    }
    Vec out = {0};
    for (int d = 0; d < buckets.len; d++) {
        for (int k = 0; k < buckets.data[d].len; k++) vec_push(&out, buckets.data[d].data[k]);
    }
    vec2_free(&buckets);
    return out;
}
//// v2
typedef struct {
    int row, column;
} Cell;

Vec find_diagonal_order(const Vec *rows, int m) {
    int total = 0, head = 0, tail = 0;
    for (int i = 0; i < m; i++) total += rows[i].len;
    Cell *queue = xmalloc((size_t)total * sizeof *queue);
    Vec out = {0};
    queue[tail++] = (Cell){0, 0};
    while (head < tail) {
        int r = queue[head].row, c = queue[head].column;
        head++;
        vec_push(&out, rows[r].data[c]);
        if (c == 0 && r + 1 < m) queue[tail++] = (Cell){r + 1, 0};
        if (c + 1 < rows[r].len) queue[tail++] = (Cell){r, c + 1};
    }
    free(queue);
    return out;
}
//// test
#define ROW(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {ROW(1, 2, 3), ROW(4, 5, 6), ROW(7, 8, 9)};
    CHECK_VEC("[1,4,2,7,5,3,8,6,9]", find_diagonal_order(one, 3));
    Vec two[] = {ROW(1, 2, 3, 4, 5), ROW(6, 7), ROW(8), ROW(9, 10, 11), ROW(12, 13, 14, 15, 16)};
    CHECK_VEC("[1,6,2,8,7,3,9,4,12,10,5,13,11,14,15,16]", find_diagonal_order(two, 5));
    CHECK_VEC("[1,2,3]", find_diagonal_order(one, 1));
}
