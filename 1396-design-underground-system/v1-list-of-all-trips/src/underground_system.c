#include "underground_system.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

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
