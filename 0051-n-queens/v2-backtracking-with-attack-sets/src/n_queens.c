#include "n_queens.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

typedef struct {
    int n;
    int *queens;          /* the column of the queen in each row */
    bool *col, *d1, *d2;  /* occupied columns and diagonals */
} Search;

static char *board(const int *queens, int n) {
    StrBuf text = {0};
    for (int r = 0; r < n; r++) {
        if (r > 0) sb_char(&text, '\n');
        for (int c = 0; c < n; c++) sb_char(&text, c == queens[r] ? 'Q' : '.');
    }
    return sb_take(&text);
}

static void place(Search *s, int r, StrVec *out) {
    if (r == s->n) {
        strvec_push(out, board(s->queens, s->n));
        return;
    }
    for (int c = 0; c < s->n; c++) {
        bool *col = &s->col[c], *d1 = &s->d1[r + c], *d2 = &s->d2[r - c + s->n - 1];
        if (*col || *d1 || *d2) continue;
        s->queens[r] = c;
        *col = *d1 = *d2 = true;
        place(s, r + 1, out);
        *col = *d1 = *d2 = false;
    }
}

StrVec solve_n_queens(int n) {
    StrVec out = {0};
    int *queens = xmalloc((size_t)n * sizeof *queens);
    bool *flags = xcalloc((size_t)(5 * n), sizeof *flags);
    Search s = {n, queens, flags, flags + n, flags + 3 * n};
    place(&s, 0, &out);
    free(queens);
    free(flags);
    return out;
}
