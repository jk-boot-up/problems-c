//// h
/*
 * The box contains stones '#', fixed obstacles '*' and empty cells '.'. Turns it to the right by 90 degrees, lets the stones
 * fall down, and writes the result to out.
 */
void rotate_the_box(int m, int n, char box[m][n + 1], char out[n][m + 1]);
//// v1
void rotate_the_box(int m, int n, char box[m][n + 1], char out[n][m + 1]) {
    for (int c = 0; c < n; c++) {
        for (int r = 0; r < m; r++) out[c][m - 1 - r] = box[r][c];
        out[c][m] = '\0';
    }
    for (int r = n - 2; r >= 0; r--) {
        for (int c = 0; c < m; c++) {
            for (int at = r; at + 1 < n && out[at][c] == '#' && out[at + 1][c] == '.'; at++) {
                out[at][c] = '.';
                out[at + 1][c] = '#';
            }
        }
    }
}
//// v2
void rotate_the_box(int m, int n, char box[m][n + 1], char out[n][m + 1]) {
    for (int c = 0; c < n; c++) {
        memset(out[c], '.', (size_t)m);
        out[c][m] = '\0';
    }
    for (int r = 0; r < m; r++) {
        int lowest = n - 1; /* lowest free place */
        for (int c = n - 1; c >= 0; c--) {
            if (box[r][c] == '#') out[lowest--][m - 1 - r] = '#';
            if (box[r][c] == '*') {
                out[c][m - 1 - r] = '*';
                lowest = c - 1;
            }
        }
    }
}
//// test
static void check(const char *expected, int m, int n, char box[m][n + 1]) {
    char out[n][m + 1], text[64] = "";
    rotate_the_box(m, n, box, out);
    for (int i = 0; i < n; i++) {
        if (i > 0) strcat(text, "/");
        strcat(text, out[i]);
    }
    CHECK_STR(expected, text);
}

TEST(examples) {
    check("./#/#", CGRID(3, "#.#"));
    check("#./##/**/..", CGRID(4, "#.*.", "##*."));
    check(".##/.##/##*/#*./#.*/#..", CGRID(6, "##*.*.", "###*..", "###.#."));
}
