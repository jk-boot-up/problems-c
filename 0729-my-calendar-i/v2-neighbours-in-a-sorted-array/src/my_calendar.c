#include "my_calendar.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

struct MyCalendar {
    int (*events)[2]; /* sorted by start */
    int size, capacity;
};

MyCalendar *my_calendar_create(void) { return xcalloc(1, sizeof(MyCalendar)); }

bool my_calendar_book(MyCalendar *c, int start, int end) {
    int lo = 0, hi = c->size; /* search the first event that does not start in front of the new one */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (c->events[mid][0] < start) lo = mid + 1; else hi = mid;
    }
    if (lo > 0 && c->events[lo - 1][1] > start) return false;
    if (lo < c->size && c->events[lo][0] < end) return false;
    if (c->size == c->capacity) {
        c->capacity = 2 * c->capacity + 8;
        c->events = xrealloc(c->events, (size_t)c->capacity * sizeof *c->events);
    }
    memmove(c->events + lo + 1, c->events + lo, (size_t)(c->size++ - lo) * sizeof *c->events);
    c->events[lo][0] = start;
    c->events[lo][1] = end;
    return true;
}

void my_calendar_free(MyCalendar *c) {
    free(c->events);
    free(c);
}
