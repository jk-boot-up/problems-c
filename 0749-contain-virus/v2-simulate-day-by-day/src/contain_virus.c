#include "contain_virus.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    Vec cells, threatened;
    int walls;
} Region;

typedef struct {
    int m, n, *cell; /* cell: 1 infected, 0 healthy, -1 isolated */
    bool *seen;
    int *stamp; /* the last region that threatens each healthy cell */
} Search;

/* Adds the cell and everything connected with it to the region with this number (from 1). */
static void explore(Search *s, int r, int c, int id, Region *region) {
    int i = r * s->n + c;
    if (r < 0 || c < 0 || r == s->m || c == s->n || s->cell[i] == -1) return;
    if (s->cell[i] == 0) {
        region->walls++;
        if (s->stamp[i] != id) vec_push(&region->threatened, i);
        s->stamp[i] = id;
        return;
    }
    if (s->seen[i]) return;
    s->seen[i] = true;
    vec_push(&region->cells, i);
    explore(s, r + 1, c, id, region);
    explore(s, r - 1, c, id, region);
    explore(s, r, c + 1, id, region);
    explore(s, r, c - 1, id, region);
}

int contain_virus(int m, int n, int is_infected[m][n]) {
    size_t size = (size_t)m * (size_t)n;
    Search s = {m, n, copy_ints(is_infected[0], m * n), xmalloc(size * sizeof(bool)), xmalloc(size * sizeof(int))};
    Region *regions = xmalloc(size * sizeof *regions);
    int total = 0;
    bool spreads = true;
    while (spreads) {
        int count = 0, worst = 0;
        memset(s.seen, 0, size * sizeof *s.seen);
        memset(s.stamp, 0, size * sizeof *s.stamp);
        for (int i = 0; i < m * n; i++) {
            if (s.cell[i] != 1 || s.seen[i]) continue;
            regions[count] = (Region){0};
            explore(&s, i / n, i % n, count + 1, &regions[count]);
            count++;
        }
        for (int k = 1; k < count; k++) {
            if (regions[k].threatened.len > regions[worst].threatened.len) worst = k;
        }
        spreads = count > 0 && regions[worst].threatened.len > 0;
        if (spreads) total += regions[worst].walls;
        for (int k = 0; k < count; k++) {
            const Vec *changed = k == worst ? &regions[k].cells : &regions[k].threatened;
            for (int i = 0; i < changed->len; i++) s.cell[changed->data[i]] = k == worst ? -1 : 1;
            vec_free(&regions[k].cells);
            vec_free(&regions[k].threatened);
        }
    }
    free(s.cell);
    free(s.seen);
    free(s.stamp);
    free(regions);
    return total;
}
