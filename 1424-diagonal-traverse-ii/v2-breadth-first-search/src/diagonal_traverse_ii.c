#include "diagonal_traverse_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

typedef struct {
    int row, column;
} Cell;

Vec find_diagonal_order(const Vec *rows, int m) {
    int total = 0, head = 0, tail = 0;
    for (int i = 0; i < m; i++) total += rows[i].len;
    Cell *queue = xmalloc((size_t)total * sizeof *queue);
    Vec out = {0};
    queue[tail++] = (Cell){0, 0};
    while (head < tail) {
        int r = queue[head].row, c = queue[head].column;
        head++;
        vec_push(&out, rows[r].data[c]);
        if (c == 0 && r + 1 < m) queue[tail++] = (Cell){r + 1, 0};
        if (c + 1 < rows[r].len) queue[tail++] = (Cell){r, c + 1};
    }
    free(queue);
    return out;
}
