#include "my_calendar.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

struct MyCalendar {
    int (*events)[2];
    int size, capacity;
};

MyCalendar *my_calendar_create(void) { return xcalloc(1, sizeof(MyCalendar)); }

bool my_calendar_book(MyCalendar *c, int start, int end) {
    for (int i = 0; i < c->size; i++) {
        if (start < c->events[i][1] && c->events[i][0] < end) return false;
    }
    if (c->size == c->capacity) {
        c->capacity = 2 * c->capacity + 8;
        c->events = xrealloc(c->events, (size_t)c->capacity * sizeof *c->events);
    }
    c->events[c->size][0] = start;
    c->events[c->size++][1] = end;
    return true;
}

void my_calendar_free(MyCalendar *c) {
    free(c->events);
    free(c);
}
