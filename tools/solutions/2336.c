//// h
/* At the beginning, the set holds all numbers from 1 on. Release it with smallest_infinite_set_free. */
typedef struct SmallestInfiniteSet SmallestInfiniteSet;

SmallestInfiniteSet *smallest_infinite_set_create(void);
/* Removes and returns the smallest number. */
int smallest_infinite_set_pop_smallest(SmallestInfiniteSet *s);
/* Puts num back; does nothing if it is in the set. */
void smallest_infinite_set_add_back(SmallestInfiniteSet *s, int num);
void smallest_infinite_set_free(SmallestInfiniteSet *s);
//// v1
struct SmallestInfiniteSet {
    HashMap removed;
};

SmallestInfiniteSet *smallest_infinite_set_create(void) { return xcalloc(1, sizeof(SmallestInfiniteSet)); }

int smallest_infinite_set_pop_smallest(SmallestInfiniteSet *s) {
    int x = 1;
    while (!map_add(&s->removed, x)) x++;
    return x;
}

void smallest_infinite_set_add_back(SmallestInfiniteSet *s, int num) { map_remove(&s->removed, num); }

void smallest_infinite_set_free(SmallestInfiniteSet *s) {
    map_free(&s->removed);
    free(s);
}
//// v2
struct SmallestInfiniteSet {
    int next; /* this number and all larger ones were never removed */
    Heap returned;
    HashMap in_heap;
};

SmallestInfiniteSet *smallest_infinite_set_create(void) {
    SmallestInfiniteSet *s = xcalloc(1, sizeof *s);
    s->next = 1;
    return s;
}

int smallest_infinite_set_pop_smallest(SmallestInfiniteSet *s) {
    if (s->returned.len == 0) return s->next++;
    long long x = heap_pop(&s->returned).key;
    map_remove(&s->in_heap, x);
    return (int)x;
}

void smallest_infinite_set_add_back(SmallestInfiniteSet *s, int num) {
    if (num < s->next && map_add(&s->in_heap, num)) heap_push(&s->returned, num, 0, 0);
}

void smallest_infinite_set_free(SmallestInfiniteSet *s) {
    heap_free(&s->returned);
    map_free(&s->in_heap);
    free(s);
}
//// test
TEST(example) {
    SmallestInfiniteSet *s = smallest_infinite_set_create();
    smallest_infinite_set_add_back(s, 2);
    for (int i = 1; i <= 3; i++) CHECK_INT(i, smallest_infinite_set_pop_smallest(s));
    smallest_infinite_set_add_back(s, 1);
    smallest_infinite_set_add_back(s, 1);
    CHECK_INT(1, smallest_infinite_set_pop_smallest(s));
    CHECK_INT(4, smallest_infinite_set_pop_smallest(s));
    CHECK_INT(5, smallest_infinite_set_pop_smallest(s));
    smallest_infinite_set_free(s);
}
