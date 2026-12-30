//// h
/* Stores the trips of customers between stations. Release it with underground_system_free. */
typedef struct UndergroundSystem UndergroundSystem;

UndergroundSystem *underground_system_create(void);
void underground_system_check_in(UndergroundSystem *u, int id, const char *station, int t);
void underground_system_check_out(UndergroundSystem *u, int id, const char *station, int t);
/* Returns the average time of all finished trips from start to end; there is at least one. */
double underground_system_average_time(const UndergroundSystem *u, const char *start, const char *end);
void underground_system_free(UndergroundSystem *u);
//// v1
typedef struct {
    int id, begin, end;
    char *from, *to; /* to is NULL during the trip */
} Trip;

struct UndergroundSystem {
    Trip *trips;
    int len, cap;
};

UndergroundSystem *underground_system_create(void) { return xcalloc(1, sizeof(UndergroundSystem)); }

void underground_system_check_in(UndergroundSystem *u, int id, const char *station, int t) {
    if (u->len == u->cap) {
        u->cap = 2 * u->cap + 8;
        u->trips = xrealloc(u->trips, (size_t)u->cap * sizeof *u->trips);
    }
    u->trips[u->len++] = (Trip){.id = id, .begin = t, .from = copy_str(station)};
}

void underground_system_check_out(UndergroundSystem *u, int id, const char *station, int t) {
    int i = u->len - 1;
    while (u->trips[i].id != id) i--; /* the last trip of this customer */
    u->trips[i].to = copy_str(station);
    u->trips[i].end = t;
}

double underground_system_average_time(const UndergroundSystem *u, const char *start, const char *end) {
    long long total = 0, count = 0;
    for (int i = 0; i < u->len; i++) {
        const Trip *trip = &u->trips[i];
        if (!trip->to || strcmp(trip->from, start) != 0 || strcmp(trip->to, end) != 0) continue;
        total += trip->end - trip->begin;
        count++;
    }
    return (double)total / (double)count;
}

void underground_system_free(UndergroundSystem *u) {
    for (int i = 0; i < u->len; i++) {
        free(u->trips[i].from);
        free(u->trips[i].to);
    }
    free(u->trips);
    free(u);
}
//// v2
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
//// sub
**Two maps.** `open` maps => **Hash maps.** `open` maps
remove it and add the duration to `stats` for the key => remove it and add the duration to `total` for the key
which holds a total and a count. The average is `total / count`. Both maps are `HashMap`. => and 1 to `count` for the same key. The average is `total / count`. All maps are hash maps from `hash_map.h`.
//// test
TEST(example) {
    UndergroundSystem *u = underground_system_create();
    underground_system_check_in(u, 45, "Leyton", 3);
    underground_system_check_in(u, 32, "Paradise", 8);
    underground_system_check_in(u, 27, "Leyton", 10);
    underground_system_check_out(u, 45, "Waterloo", 15);
    underground_system_check_out(u, 27, "Waterloo", 20);
    underground_system_check_out(u, 32, "Cambridge", 22);
    CHECK_NEAR(14.0, underground_system_average_time(u, "Paradise", "Cambridge"));
    CHECK_NEAR(11.0, underground_system_average_time(u, "Leyton", "Waterloo"));
    underground_system_check_in(u, 10, "Leyton", 24);
    CHECK_NEAR(11.0, underground_system_average_time(u, "Leyton", "Waterloo"));
    underground_system_check_out(u, 10, "Waterloo", 38);
    CHECK_NEAR(12.0, underground_system_average_time(u, "Leyton", "Waterloo"));
    underground_system_free(u);
}

TEST(direction_matters_and_open_trips_are_released) {
    UndergroundSystem *u = underground_system_create();
    underground_system_check_in(u, 1, "A", 0);
    underground_system_check_out(u, 1, "B", 5);
    underground_system_check_in(u, 1, "B", 10);
    underground_system_check_out(u, 1, "A", 30);
    underground_system_check_in(u, 2, "A", 40);
    CHECK_NEAR(5.0, underground_system_average_time(u, "A", "B"));
    CHECK_NEAR(20.0, underground_system_average_time(u, "B", "A"));
    underground_system_free(u);
}
