//// h
/*
 * For each of the k queries q: start in the upper left cell and move to neighbours (four directions) as long as the numbers
 * are smaller than q. Writes the number of different cells that can be reached to out.
 */
void max_points(int m, int n, int grid[m][n], const int *queries, int k, int *out);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

static int reach(int m, int n, int grid[m][n], int limit) {
    if (grid[0][0] >= limit) return 0;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), tail = 0; /* cells as r * n + c */
    seen[0] = true;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        for (int d = 0; d < 4; d++) {
            int r = queue[head] / n + DIRS[d][0], c = queue[head] % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c] || grid[r][c] >= limit) continue;
            seen[r * n + c] = true;
            queue[tail++] = r * n + c;
        }
    }
    free(seen);
    free(queue);
    return tail;
}

void max_points(int m, int n, int grid[m][n], const int *queries, int k, int *out) {
    for (int q = 0; q < k; q++) out[q] = reach(m, n, grid, queries[q]);
}
//// v2
static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

void max_points(int m, int n, int grid[m][n], const int *queries, int k, int *out) {
    int (*order)[2] = xmalloc((size_t)k * sizeof *order), points = 0; /* {query, index} */
    for (int q = 0; q < k; q++) {
        order[q][0] = queries[q];
        order[q][1] = q;
    }
    qsort(order, (size_t)k, sizeof *order, cmp_first);
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    Heap border = {0}; /* number and cell r * n + c */
    heap_push(&border, grid[0][0], 0, 0);
    seen[0] = true;
    for (int q = 0; q < k; q++) {
        while (border.len > 0 && heap_top(&border).key < order[q][0]) {
            int cell = (int)heap_pop(&border).value;
            points++;
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c]) continue;
                seen[r * n + c] = true;
                heap_push(&border, grid[r][c], 0, r * n + c);
            }
        }
        out[order[q][1]] = points;
    }
    free(order);
    free(seen);
    heap_free(&border);
}
//// test
TEST(examples) {
    int out[3];
    max_points(GRID(3, {1, 2, 3}, {2, 5, 7}, {3, 5, 1}), INTS(5, 6, 2), out);
    CHECK_ARR(out, 3, 5, 8, 1);
    max_points(GRID(3, {5, 2, 1}, {1, 1, 2}), INTS(3), out);
    CHECK_ARR(out, 1, 0);
    max_points(GRID(2, {1, 2}, {3, 4}), INTS(9, 5, 2), out);
    CHECK_ARR(out, 3, 4, 4, 1);
}
