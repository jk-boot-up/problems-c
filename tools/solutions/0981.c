//// h
/* A map that keeps every value a key has had. Release it with time_map_free. */
typedef struct TimeMap TimeMap;

TimeMap *time_map_create(void);
/* The timestamps of a key must rise from call to call. */
void time_map_set(TimeMap *m, const char *key, const char *value, int timestamp);
/* Returns the value the key had at that time, or "". The text belongs to the map. */
const char *time_map_get(const TimeMap *m, const char *key, int timestamp);
void time_map_free(TimeMap *m);
//// v1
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
    for (int i = list->times.len - 1; i >= 0; i--) {
        if (list->times.data[i] <= timestamp) return list->values.data[i];
    }
    return "";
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
//// v2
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
//// test
TEST(example) {
    TimeMap *m = time_map_create();
    time_map_set(m, "foo", "bar", 1);
    CHECK_STR("bar", time_map_get(m, "foo", 1));
    CHECK_STR("bar", time_map_get(m, "foo", 3));
    time_map_set(m, "foo", "bar2", 4);
    CHECK_STR("bar2", time_map_get(m, "foo", 4));
    CHECK_STR("bar2", time_map_get(m, "foo", 5));
    CHECK_STR("", time_map_get(m, "foo", 0));
    CHECK_STR("", time_map_get(m, "missing", 9));
    time_map_free(m);
}
