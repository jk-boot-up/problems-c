#include "time_map.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

typedef struct {
    Vec times;
    StrVec values;
} Entries;

struct TimeMap {
    StrMap entries; /* key -> pointer to its Entries */
};

TimeMap *time_map_create(void) { return xcalloc(1, sizeof(TimeMap)); }

static Entries *entries_of(const TimeMap *m, const char *key) {
    return (Entries *)(intptr_t)smap_get(&m->entries, key, 0);
}

void time_map_set(TimeMap *m, const char *key, const char *value, int timestamp) {
    Entries *list = entries_of(m, key);
    if (!list) {
        list = xcalloc(1, sizeof *list);
        smap_put(&m->entries, key, (long long)(intptr_t)list);
    }
    vec_push(&list->times, timestamp);
    strvec_push(&list->values, copy_str(value));
}

const char *time_map_get(const TimeMap *m, const char *key, int timestamp) {
    const Entries *list = entries_of(m, key);
    if (!list) return "";
    int lo = 0, hi = list->times.len - 1, found = -1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (list->times.data[mid] <= timestamp) {
            found = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return found < 0 ? "" : list->values.data[found];
}

void time_map_free(TimeMap *m) {
    for (MapEntry *e = smap_next(&m->entries, NULL); e; e = smap_next(&m->entries, e)) {
        Entries *list = (Entries *)(intptr_t)e->value;
        vec_free(&list->times);
        strvec_free(&list->values);
        free(list);
    }
    smap_free(&m->entries);
    free(m);
}
