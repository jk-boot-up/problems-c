#include "zigzag_conversion.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
