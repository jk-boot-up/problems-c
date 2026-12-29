//// h
/* All rows and columns of the matrix are sorted. Returns its k-th smallest number (k >= 1), counting equal ones separately. */
int kth_smallest(int n, int matrix[n][n], int k);
//// v1
int kth_smallest(int n, int matrix[n][n], int k) {
    Heap heap = {0}; /* the next number of each row, together with its cell */
    for (int r = 0; r < n; r++) heap_push(&heap, matrix[r][0], 0, r * n);
    while (--k > 0) {
        int cell = (int)heap_pop(&heap).value, r = cell / n, c = cell % n;
        if (c + 1 < n) heap_push(&heap, matrix[r][c + 1], 0, cell + 1);
    }
    int result = (int)heap_top(&heap).key;
    heap_free(&heap);
    return result;
}
//// v2
static int count_at_most(int n, int m[n][n], long long x) {
    int row = n - 1, col = 0, count = 0;
    while (row >= 0 && col < n) {
        if (m[row][col] <= x) {
            count += row + 1;
            col++;
        } else {
            row--;
        }
    }
    return count;
}

int kth_smallest(int n, int matrix[n][n], int k) {
    long long lo = matrix[0][0], hi = matrix[n - 1][n - 1];
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (count_at_most(n, matrix, mid) < k) lo = mid + 1; else hi = mid;
    }
    return (int)lo;
}
//// test
TEST(examples) {
    int three[3][3] = {{1, 5, 9}, {10, 11, 13}, {12, 13, 15}}, one[1][1] = {{-5}}, two[2][2] = {{1, 2}, {1, 3}};
    CHECK_INT(13, kth_smallest(3, three, 8));
    CHECK_INT(-5, kth_smallest(1, one, 1));
    CHECK_INT(1, kth_smallest(2, two, 2));
    CHECK_INT(1, kth_smallest(3, three, 1));
    CHECK_INT(15, kth_smallest(3, three, 9));
}

TEST(extremes) {
    int m[2][2] = {{-1000000000, 1000000000}, {1000000000, 1000000000}};
    CHECK_INT(-1000000000, kth_smallest(2, m, 1));
    CHECK_INT(1000000000, kth_smallest(2, m, 2));
}
