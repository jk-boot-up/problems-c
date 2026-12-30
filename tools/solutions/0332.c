//// h
/*
 * Each ticket is {from, to}, two airport codes of three letters. Returns the alphabetically first trip that begins at JFK
 * and uses all n tickets. The caller frees it.
 */
StrVec find_itinerary(char *(*tickets)[2], int n);
//// v1
static int by_destination(const void *a, const void *b) {
    return strcmp((*(char *(*)[2])a)[1], (*(char *(*)[2])b)[1]);
}

/* way[0..len-1] is the trip so far. */
static bool travel(char *(*tickets)[2], int n, bool *used, char **way, int len) {
    if (len == n + 1) return true;
    for (int i = 0; i < n; i++) {
        if (used[i] || strcmp(tickets[i][0], way[len - 1]) != 0) continue;
        used[i] = true;
        way[len] = tickets[i][1];
        if (travel(tickets, n, used, way, len + 1)) return true;
        used[i] = false;
    }
    return false;
}

StrVec find_itinerary(char *(*tickets)[2], int n) {
    char *(*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, tickets, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_destination);
    bool *used = xcalloc((size_t)n, sizeof *used);
    char **way = xmalloc((size_t)(n + 1) * sizeof *way);
    way[0] = "JFK";
    StrVec out = {0};
    if (travel(sorted, n, used, way, 1)) {
        for (int i = 0; i <= n; i++) strvec_push(&out, copy_str(way[i]));
    }
    free(way);
    free(used);
    free(sorted);
    return out;
}
//// v2
/* A code as a number, so that a smaller number comes first in the alphabet. */
static int number_of(const char *code) {
    return code[0] << 16 | code[1] << 8 | code[2];
}

StrVec find_itinerary(char *(*tickets)[2], int n) {
    StrMap index = {0}; /* airport -> its place in next */
    Heap *next = xcalloc((size_t)n, sizeof *next); /* the destinations that are left; the value is the ticket */
    for (int i = 0; i < n; i++) {
        if (!smap_has(&index, tickets[i][0])) smap_put(&index, tickets[i][0], index.map.size);
        heap_push(&next[smap_get(&index, tickets[i][0], 0)], number_of(tickets[i][1]), 0, i);
    }
    char **stack = xmalloc((size_t)(n + 1) * sizeof *stack);
    int size = 0;
    stack[size++] = "JFK";
    StrVec route = {0}; /* from the end to the beginning */
    while (size > 0) {
        long long at = smap_get(&index, stack[size - 1], -1);
        if (at >= 0 && next[at].len > 0) {
            stack[size++] = tickets[heap_pop(&next[at]).value][1];
        } else {
            strvec_push(&route, copy_str(stack[--size]));
        }
    }
    for (int l = 0, r = route.len - 1; l < r; l++, r--) {
        char *t = route.data[l];
        route.data[l] = route.data[r];
        route.data[r] = t;
    }
    for (int i = 0; i < n; i++) heap_free(&next[i]);
    free(next);
    free(stack);
    smap_free(&index);
    return route;
}
//// sub
min-heap of destinations (`HashMap`). => min-heap of destinations; the three letters of a code make up the number that is the heap key.
//// test
TEST(examples) {
    char *one[][2] = {{"MUC", "LHR"}, {"JFK", "MUC"}, {"SFO", "SJC"}, {"LHR", "SFO"}};
    CHECK_STRVEC("[JFK,MUC,LHR,SFO,SJC]", find_itinerary(one, 4));
    char *two[][2] = {{"JFK", "SFO"}, {"JFK", "ATL"}, {"SFO", "ATL"}, {"ATL", "JFK"}, {"ATL", "SFO"}};
    CHECK_STRVEC("[JFK,ATL,JFK,SFO,ATL,SFO]", find_itinerary(two, 5));
}

TEST(dead_end_first) {
    char *tickets[][2] = {{"JFK", "KUL"}, {"JFK", "NRT"}, {"NRT", "JFK"}};
    CHECK_STRVEC("[JFK,NRT,JFK,KUL]", find_itinerary(tickets, 3));
}
