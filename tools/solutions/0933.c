//// h
/* Counts calls. Release it with recent_counter_free. */
typedef struct RecentCounter RecentCounter;

RecentCounter *recent_counter_create(void);
/* Adds a call at time t, later than all before, and returns the number of calls from t - 3000 to t. */
int recent_counter_ping(RecentCounter *r, int t);
void recent_counter_free(RecentCounter *r);
//// v1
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
//// v2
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
//// test
TEST(example) {
    RecentCounter *r = recent_counter_create();
    CHECK_INT(1, recent_counter_ping(r, 1));
    CHECK_INT(2, recent_counter_ping(r, 100));
    CHECK_INT(3, recent_counter_ping(r, 3001));
    CHECK_INT(3, recent_counter_ping(r, 3002));
    recent_counter_free(r);
}

TEST(full_window) {
    RecentCounter *r = recent_counter_create();
    for (int t = 1; t <= 10000; t++) CHECK_INT(t < 3001 ? t : 3001, recent_counter_ping(r, t));
    recent_counter_free(r);
}
