#include "largest_rearranged_submatrix.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int column, height;
} Run;

int largest_submatrix(int m, int n, int matrix[m][n]) {
    Run *runs = xmalloc((size_t)n * sizeof *runs); /* the columns with ones up to this row, the highest first */
    bool *kept = xmalloc((size_t)n * sizeof *kept);
    int size = 0, best = 0;
    for (int r = 0; r < m; r++) {
        int count = 0;
        memset(kept, 0, (size_t)n * sizeof *kept);
        for (int i = 0; i < size; i++) {
            if (matrix[r][runs[i].column] == 0) continue;
            kept[runs[i].column] = true;
            runs[count++] = (Run){runs[i].column, runs[i].height + 1};
        }
        for (int c = 0; c < n; c++) {
            if (matrix[r][c] == 1 && !kept[c]) runs[count++] = (Run){c, 1};
        }
        size = count;
        for (int i = 0; i < size; i++) best = imax(best, (i + 1) * runs[i].height);
    }
    free(runs);
    free(kept);
    return best;
}
