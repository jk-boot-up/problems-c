#include "critical_connections.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    Vec *graph;
    int *order; /* number of the visit, from 1 on; 0 = not visited */
    int *low;   /* smallest number that can be reached from the subtree without the edge to its parent */
    int time;
    Vec2 bridges;
} State;

static void visit(State *s, int u, int parent) {
    s->order[u] = s->low[u] = ++s->time;
    for (int i = 0; i < s->graph[u].len; i++) {
        int v = s->graph[u].data[i];
        if (v == parent) continue;
        if (s->order[v] == 0) visit(s, v, u);
        s->low[u] = imin(s->low[u], s->low[v]);
        if (s->low[v] > s->order[u]) vec2_push(&s->bridges, vec_copy((int[]){u, v}, 2));
    }
}

Vec2 critical_connections(int n, int (*connections)[2], int count) {
    size_t size = (size_t)n;
    State s = {.graph = xcalloc(size, sizeof(Vec)), .order = xcalloc(size, sizeof(int)), .low = xcalloc(size, sizeof(int))};
    for (int i = 0; i < count; i++) {
        vec_push(&s.graph[connections[i][0]], connections[i][1]);
        vec_push(&s.graph[connections[i][1]], connections[i][0]);
    }
    visit(&s, 0, -1);
    for (int i = 0; i < n; i++) vec_free(&s.graph[i]);
    free(s.graph);
    free(s.order);
    free(s.low);
    return s.bridges;
}
