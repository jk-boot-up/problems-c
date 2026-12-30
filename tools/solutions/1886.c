//// h
/* Returns whether the matrix gives the target after some number of turns by 90 degrees. */
bool find_rotation(int n, int mat[n][n], int target[n][n]);
//// v1
bool find_rotation(int n, int mat[n][n], int target[n][n]) {
    size_t size = (size_t)n * sizeof *mat;
    int (*now)[n] = xmalloc(size), (*rotated)[n] = xmalloc(size);
    memcpy(now, mat, size);
    bool found = memcmp(now, target, size) == 0;
    for (int turn = 0; turn < 3 && !found; turn++) {
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) rotated[c][n - 1 - r] = now[r][c];
        }
        memcpy(now, rotated, size);
        found = memcmp(now, target, size) == 0;
    }
    free(now);
    free(rotated);
    return found;
}
//// v2
bool find_rotation(int n, int mat[n][n], int target[n][n]) {
    int last = n - 1;
    bool by0 = true, by90 = true, by180 = true, by270 = true;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            by0 &= mat[r][c] == target[r][c];
            by90 &= mat[r][c] == target[c][last - r];
            by180 &= mat[r][c] == target[last - r][last - c];
            by270 &= mat[r][c] == target[last - c][r];
        }
    }
    return by0 || by90 || by180 || by270;
}
//// test
TEST(examples) {
    int a[][2] = {{0, 1}, {1, 0}}, b[][2] = {{1, 0}, {0, 1}}, c[][2] = {{0, 1}, {1, 1}};
    int d[][3] = {{0, 0, 0}, {0, 1, 0}, {1, 1, 1}}, e[][3] = {{1, 1, 1}, {0, 1, 0}, {0, 0, 0}};
    CHECK(find_rotation(2, a, b));
    CHECK(!find_rotation(2, c, b));
    CHECK(find_rotation(3, d, e));
}
