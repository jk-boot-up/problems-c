//// h
/* A calendar without double bookings. Release it with my_calendar_free. */
typedef struct MyCalendar MyCalendar;

MyCalendar *my_calendar_create(void);
/* Books the time from start up to, but without, end; returns false and books nothing if another event overlaps. */
bool my_calendar_book(MyCalendar *c, int start, int end);
void my_calendar_free(MyCalendar *c);
//// v1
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
//// v2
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
//// sub
Neighbours in a sorted map => Neighbours in a sorted array
A `TreeMap` maps start to end. The event with the largest start not after the new one => An array holds the events in order, and a binary search finds the place of the new one. The event in front of it
**O(log n)** — per booking. => **O(n)** — per booking: the search takes O(log n), but `memmove` shifts the later events, which is very fast.
//// test
TEST(example) {
    MyCalendar *c = my_calendar_create();
    CHECK(my_calendar_book(c, 10, 20));
    CHECK(!my_calendar_book(c, 15, 25));
    CHECK(my_calendar_book(c, 20, 30));
    CHECK(!my_calendar_book(c, 5, 40));
    CHECK(!my_calendar_book(c, 22, 25));
    CHECK(my_calendar_book(c, 5, 10));
    my_calendar_free(c);
}

TEST(matches_time_table) {
    MyCalendar *c = my_calendar_create();
    bool busy[300] = {false};
    unsigned seed = 6;
    for (int i = 0; i < 500; i++) {
        seed = seed * 1103515245u + 12345u;
        int start = (int)(seed / 65536 % 290), end = start + 1 + (int)(seed / 16777216 % 8);
        bool open = true;
        for (int t = start; t < end; t++) open &= !busy[t];
        CHECK_INT(open, my_calendar_book(c, start, end));
        for (int t = start; t < end; t++) busy[t] = true && (open || busy[t]);
    }
    my_calendar_free(c);
}
