//// h
/* Writes s in a zigzag over num_rows rows and returns it read row by row. The caller frees it. */
char *convert(const char *s, int num_rows);
//// v1
char *convert(const char *s, int num_rows) {
    if (num_rows == 1) return copy_str(s);
    int n = (int)strlen(s), r = 0, c = 0;
    char *grid = xcalloc((size_t)num_rows * (size_t)n, 1); /* cell (r, c) is grid[r * n + c] */
    bool down = true;
    for (int i = 0; i < n; i++) {
        grid[r * n + c] = s[i];
        if (r == num_rows - 1) down = false;
        else if (r == 0) down = true;
        if (down) {
            r++;
        } else {
            r--;
            c++;
        }
    }
    StrBuf out = {0};
    for (int i = 0; i < num_rows * n; i++) {
        if (grid[i]) sb_char(&out, grid[i]);
    }
    free(grid);
    return sb_take(&out);
}
//// v2
char *convert(const char *s, int num_rows) {
    int n = (int)strlen(s);
    if (num_rows == 1 || num_rows >= n) {
        return copy_str(s);
    }
    StrBuf *rows = xcalloc((size_t)num_rows, sizeof *rows);
    int row = 0, step = 1;
    for (int i = 0; i < n; i++) {
        sb_char(&rows[row], s[i]);
        if (row == 0) {
            step = 1;
        } else if (row == num_rows - 1) {
            step = -1;
        }
        row += step;
    }
    StrBuf out = {0};
    for (int i = 0; i < num_rows; i++) {
        sb_mem(&out, rows[i].data, rows[i].len);
        free(rows[i].data);
    }
    free(rows);
    return sb_take(&out);
}
//// test
TEST(three_rows) {
    CHECK_STR_FREE("PAHNAPLSIIGYIR", convert("PAYPALISHIRING", 3));
}

TEST(four_rows) {
    CHECK_STR_FREE("PINALSIGYAHRPI", convert("PAYPALISHIRING", 4));
}

TEST(one_row) {
    CHECK_STR_FREE("AB", convert("AB", 1));
}
