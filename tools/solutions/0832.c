//// h
/* Reverses each row of the image and replaces 0 by 1 and 1 by 0, in place. */
void flip_and_invert_image(int n, int image[n][n]);
//// v1
void flip_and_invert_image(int n, int image[n][n]) {
    int (*out)[n] = xmalloc((size_t)n * sizeof *out);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) out[r][c] = 1 - image[r][n - 1 - c];
    }
    memcpy(image, out, (size_t)n * sizeof *out);
    free(out);
}
//// v2
void flip_and_invert_image(int n, int image[n][n]) {
    for (int i = 0; i < n; i++) {
        int *row = image[i];
        for (int l = 0, r = n - 1; l <= r; l++, r--) {
            int left = row[l];
            row[l] = row[r] ^ 1;
            row[r] = left ^ 1;
        }
    }
}
//// sub
The input stays unchanged. => The new matrix is copied back at the end, so no cell is overwritten too early.
//// test
TEST(examples) {
    int a[][3] = {{1, 1, 0}, {1, 0, 1}, {0, 0, 0}};
    int b[][4] = {{1, 1, 0, 0}, {1, 0, 0, 1}, {0, 1, 1, 1}, {1, 0, 1, 0}};
    flip_and_invert_image(3, a);
    CHECK_GRID(a, 1, 0, 0, 0, 1, 0, 1, 1, 1);
    flip_and_invert_image(4, b);
    CHECK_GRID(b, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0);
}
