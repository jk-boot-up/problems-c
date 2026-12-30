//// h
/*
 * Infected cells (1) infect all healthy neighbours (0) every night. Each day, the region that threatens the most cells is
 * surrounded with walls, one per border to a healthy cell. Returns the number of walls until nothing changes any more.
 */
int contain_virus(int m, int n, int is_infected[m][n]);
//// v1
typedef struct {
    int m, n, *cell, *parent; /* cell: 1 infected, 0 healthy, -1 isolated */
} Grid;

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

static void join_regions(Grid *g) {
    for (int i = 0; i < g->m * g->n; i++) g->parent[i] = i;
    for (int i = 0; i < g->m * g->n; i++) {
        if (g->cell[i] != 1) continue;
        if (i >= g->n && g->cell[i - g->n] == 1) g->parent[find(g->parent, i)] = find(g->parent, i - g->n);
        if (i % g->n > 0 && g->cell[i - 1] == 1) g->parent[find(g->parent, i)] = find(g->parent, i - 1);
    }
}

/* Writes the regions of the four neighbours, or -1 for those that are not infected. */
static void regions_around(Grid *g, int i, int around[4]) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (int d = 0; d < 4; d++) {
        int r = i / g->n + DIRS[d][0], c = i % g->n + DIRS[d][1];
        bool infected = r >= 0 && c >= 0 && r < g->m && c < g->n && g->cell[r * g->n + c] == 1;
        around[d] = infected ? find(g->parent, r * g->n + c) : -1;
    }
}

int contain_virus(int m, int n, int is_infected[m][n]) {
    int size = m * n, total = 0;
    Grid g = {m, n, copy_ints(is_infected[0], size), xmalloc((size_t)size * sizeof(int))};
    int *next = xmalloc((size_t)size * sizeof *next), *threatened = xmalloc((size_t)size * sizeof *threatened);
    int *walls = xmalloc((size_t)size * sizeof *walls), around[4];
    while (true) {
        join_regions(&g);
        memset(threatened, 0, (size_t)size * sizeof *threatened);
        memset(walls, 0, (size_t)size * sizeof *walls);
        for (int i = 0; i < size; i++) {
            if (g.cell[i] != 0) continue;
            regions_around(&g, i, around);
            for (int d = 0; d < 4; d++) {
                if (around[d] < 0) continue;
                walls[around[d]]++;
                bool known = false;
                for (int e = 0; e < d; e++) known |= around[e] == around[d];
                if (!known) threatened[around[d]]++;
            }
        }
        int worst = 0;
        for (int i = 0; i < size; i++) {
            if (threatened[i] > threatened[worst]) worst = i;
        }
        if (threatened[worst] == 0) break;
        total += walls[worst];
        for (int i = 0; i < size; i++) {
            next[i] = g.cell[i] == 1 && find(g.parent, i) == worst ? -1 : g.cell[i];
            if (g.cell[i] != 0) continue;
            regions_around(&g, i, around);
            for (int d = 0; d < 4; d++) {
                if (around[d] >= 0 && around[d] != worst) next[i] = 1;
            }
        }
        memcpy(g.cell, next, (size_t)size * sizeof *next);
    }
    free(g.cell);
    free(g.parent);
    free(next);
    free(threatened);
    free(walls);
    return total;
}
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(10, contain_virus(GRID(8, {0, 1, 0, 0, 0, 0, 0, 1}, {0, 1, 0, 0, 0, 0, 0, 1}, {0, 0, 0, 0, 0, 0, 0, 1},
                                     {0, 0, 0, 0, 0, 0, 0, 0})));
    CHECK_INT(4, contain_virus(GRID(3, {1, 1, 1}, {1, 0, 1}, {1, 1, 1})));
    CHECK_INT(13, contain_virus(GRID(9, {1, 1, 1, 0, 0, 0, 0, 0, 0}, {1, 0, 1, 0, 1, 1, 1, 1, 1},
                                     {1, 1, 1, 0, 0, 0, 0, 0, 0})));
    CHECK_INT(0, contain_virus(GRID(1, {1})));
}
