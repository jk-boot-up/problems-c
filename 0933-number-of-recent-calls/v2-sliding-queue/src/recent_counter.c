#include "recent_counter.h"

#include <stdlib.h>

#include "alloc.h"

#define WINDOW 3001 /* so many calls fit between t - 3000 and t */

struct RecentCounter { /* a queue in a ring: after the last place comes place 0 */
    int pings[WINDOW + 1];
    int head, size;
};

RecentCounter *recent_counter_create(void) { return xcalloc(1, sizeof(RecentCounter)); }

int recent_counter_ping(RecentCounter *r, int t) {
    r->pings[(r->head + r->size++) % (WINDOW + 1)] = t;
    while (r->pings[r->head] < t - 3000) {
        r->head = (r->head + 1) % (WINDOW + 1);
        r->size--;
    }
    return r->size;
}

void recent_counter_free(RecentCounter *r) { free(r); }
