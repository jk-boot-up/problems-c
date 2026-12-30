#include "n_queens.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static bool peaceful(const int *column, int n) {
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (b - a == abs(column[a] - column[b])) return false;
        }
    }
    return true;
}

static char *board(const int *column, int n) {
    StrBuf text = {0};
    for (int r = 0; r < n; r++) {
        if (r > 0) sb_char(&text, '\n');
        for (int c = 0; c < n; c++) sb_char(&text, c == column[r] ? 'Q' : '.');
    }
    return sb_take(&text);
}

static void place(int n, int row, int *column, bool *used, StrVec *out) {
    if (row == n) {
        if (peaceful(column, n)) strvec_push(out, board(column, n));
        return;
    }
    for (int c = 0; c < n; c++) {
        if (used[c]) continue;
        used[c] = true;
        column[row] = c;
        place(n, row + 1, column, used, out);
        used[c] = false;
    }
}

StrVec solve_n_queens(int n) {
    StrVec out = {0};
    int *column = xmalloc((size_t)n * sizeof *column);
    bool *used = xcalloc((size_t)n, sizeof *used);
    place(n, 0, column, used, &out);
    free(column);
    free(used);
    return out;
}
