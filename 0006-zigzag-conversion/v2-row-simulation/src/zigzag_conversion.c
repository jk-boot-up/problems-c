#include "zigzag_conversion.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
