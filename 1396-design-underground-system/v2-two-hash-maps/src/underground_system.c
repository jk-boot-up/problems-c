#include "underground_system.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

typedef struct {
    char *station;
    int time;
} CheckIn;

struct UndergroundSystem {
    HashMap open;        /* customer -> pointer to the CheckIn */
    StrMap total, count; /* "from,to" -> time and number of all trips */
};

/* Returns the key of a pair of stations; the caller frees it. */
static char *pair_key(const char *from, const char *to) {
    StrBuf key = {0};
    sb_str(&key, from);
    sb_char(&key, ',');
    sb_str(&key, to);
    return sb_take(&key);
}

UndergroundSystem *underground_system_create(void) { return xcalloc(1, sizeof(UndergroundSystem)); }

void underground_system_check_in(UndergroundSystem *u, int id, const char *station, int t) {
    CheckIn *in = xmalloc(sizeof *in);
    *in = (CheckIn){copy_str(station), t};
    map_put(&u->open, id, (intptr_t)in);
}

void underground_system_check_out(UndergroundSystem *u, int id, const char *station, int t) {
    CheckIn *in = (CheckIn *)(intptr_t)map_get(&u->open, id, 0);
    map_remove(&u->open, id);
    char *key = pair_key(in->station, station);
    *smap_at(&u->total, key) += t - in->time;
    ++*smap_at(&u->count, key);
    free(key);
    free(in->station);
    free(in);
}

double underground_system_average_time(const UndergroundSystem *u, const char *start, const char *end) {
    char *key = pair_key(start, end);
    double average = (double)smap_get(&u->total, key, 0) / (double)smap_get(&u->count, key, 1);
    free(key);
    return average;
}

void underground_system_free(UndergroundSystem *u) {
    for (MapEntry *e = map_next(&u->open, NULL); e; e = map_next(&u->open, e)) {
        CheckIn *in = (CheckIn *)(intptr_t)e->value;
        free(in->station);
        free(in);
    }
    map_free(&u->open);
    smap_free(&u->total);
    smap_free(&u->count);
    free(u);
}
