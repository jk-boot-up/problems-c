#include "recent_counter.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct RecentCounter {
    Vec times;
};

RecentCounter *recent_counter_create(void) { return xcalloc(1, sizeof(RecentCounter)); }

int recent_counter_ping(RecentCounter *r, int t) {
    vec_push(&r->times, t);
    int lo = 0, hi = r->times.len;
    while (lo < hi) { /* the first time that is at least t - 3000 */
        int mid = lo + (hi - lo) / 2;
        if (r->times.data[mid] < t - 3000) lo = mid + 1; else hi = mid;
    }
    return r->times.len - lo;
}

void recent_counter_free(RecentCounter *r) {
    vec_free(&r->times);
    free(r);
}
