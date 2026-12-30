#include "reconstruct_itinerary.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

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
