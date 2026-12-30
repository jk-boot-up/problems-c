#include "walking_robot.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int line, place;
} Obstacle;

static int by_line(const void *a, const void *b) {
    const Obstacle *p = a, *q = b;
    return p->line != q->line ? cmp_int(&p->line, &q->line) : cmp_int(&p->place, &q->place);
}

/* Returns where a walk along the line ends that goes by steps (negative: backwards) from the place from. */
static int walk(const Obstacle *sorted, int count, int line, int from, int by) {
    int lo = 0, hi = count; /* search the first obstacle that lies behind the place, or at it if we walk backwards */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        const Obstacle *o = &sorted[mid];
        bool before = o->line != line ? o->line < line : by > 0 ? o->place <= from : o->place < from;
        if (before) lo = mid + 1; else hi = mid;
    }
    if (by > 0 && lo < count && sorted[lo].line == line) return imin(from + by, sorted[lo].place - 1);
    if (by < 0 && lo > 0 && sorted[lo - 1].line == line) return imax(from + by, sorted[lo - 1].place + 1);
    return from + by;
}

int robot_sim(const int *commands, int n, int (*obstacles)[2], int count) {
    size_t size = ((size_t)count + 1) * sizeof(Obstacle);
    Obstacle *columns = xmalloc(size), *rows = xmalloc(size);
    for (int i = 0; i < count; i++) {
        columns[i] = (Obstacle){obstacles[i][0], obstacles[i][1]};
        rows[i] = (Obstacle){obstacles[i][1], obstacles[i][0]};
    }
    qsort(columns, (size_t)count, sizeof *columns, by_line);
    qsort(rows, (size_t)count, sizeof *rows, by_line);
    int x = 0, y = 0, d = 0, best = 0; /* d: 0 north, 1 east, 2 south, 3 west */
    for (int i = 0; i < n; i++) {
        int c = commands[i];
        if (c < 0) {
            d = (d + (c == -1 ? 1 : 3)) % 4;
            continue;
        }
        if (d % 2 == 0) y = walk(columns, count, x, y, d == 0 ? c : -c);
        else x = walk(rows, count, y, x, d == 1 ? c : -c);
        best = imax(best, x * x + y * y);
    }
    free(columns);
    free(rows);
    return best;
}
