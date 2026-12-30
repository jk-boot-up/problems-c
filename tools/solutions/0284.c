//// h
/* An iterator over numbers: two functions that receive its state. next may be called only while has_next returns true. */
typedef struct {
    bool (*has_next)(void *state);
    int (*next)(void *state);
    void *state;
} Iterator;

/* An iterator that also shows its next number without moving on. Release it with peeking_iterator_free. */
typedef struct PeekingIterator PeekingIterator;

/* Reads from inner, whose state must exist as long as the new iterator. */
PeekingIterator *peeking_iterator_create(Iterator inner);
/* peek and next may be called only while peeking_iterator_has_next returns true. */
int peeking_iterator_peek(const PeekingIterator *it);
int peeking_iterator_next(PeekingIterator *it);
bool peeking_iterator_has_next(const PeekingIterator *it);
void peeking_iterator_free(PeekingIterator *it);
//// v1
struct PeekingIterator {
    Vec values;
    int position;
};

PeekingIterator *peeking_iterator_create(Iterator inner) {
    PeekingIterator *it = xcalloc(1, sizeof *it);
    while (inner.has_next(inner.state)) vec_push(&it->values, inner.next(inner.state));
    return it;
}

int peeking_iterator_peek(const PeekingIterator *it) { return it->values.data[it->position]; }

int peeking_iterator_next(PeekingIterator *it) { return it->values.data[it->position++]; }

bool peeking_iterator_has_next(const PeekingIterator *it) { return it->position < it->values.len; }

void peeking_iterator_free(PeekingIterator *it) {
    vec_free(&it->values);
    free(it);
}
//// v2
struct PeekingIterator {
    Iterator inner;
    int ahead;
    bool has_ahead;
};

static void advance(PeekingIterator *it) {
    it->has_ahead = it->inner.has_next(it->inner.state);
    if (it->has_ahead) it->ahead = it->inner.next(it->inner.state);
}

PeekingIterator *peeking_iterator_create(Iterator inner) {
    PeekingIterator *it = xcalloc(1, sizeof *it);
    it->inner = inner;
    advance(it);
    return it;
}

int peeking_iterator_peek(const PeekingIterator *it) { return it->ahead; }

int peeking_iterator_next(PeekingIterator *it) {
    int value = it->ahead;
    advance(it);
    return value;
}

bool peeking_iterator_has_next(const PeekingIterator *it) { return it->has_ahead; }

void peeking_iterator_free(PeekingIterator *it) { free(it); }
//// test
typedef struct {
    const int *values;
    int n, position;
} Array;

static bool array_has_next(void *state) {
    const Array *a = state;
    return a->position < a->n;
}

static int array_next(void *state) {
    Array *a = state;
    return a->values[a->position++];
}

static PeekingIterator *over(Array *a) {
    return peeking_iterator_create((Iterator){array_has_next, array_next, a});
}

TEST(example) {
    Array a = {(int[]){1, 2, 3}, 3, 0};
    PeekingIterator *it = over(&a);
    CHECK_INT(1, peeking_iterator_next(it));
    CHECK_INT(2, peeking_iterator_peek(it));
    CHECK_INT(2, peeking_iterator_peek(it));
    CHECK_INT(2, peeking_iterator_next(it));
    CHECK_INT(3, peeking_iterator_next(it));
    CHECK(!peeking_iterator_has_next(it));
    peeking_iterator_free(it);
}

TEST(peek_first_and_empty) {
    Array one = {(int[]){7}, 1, 0}, none = {0};
    PeekingIterator *it = over(&one);
    CHECK(peeking_iterator_has_next(it));
    CHECK_INT(7, peeking_iterator_peek(it));
    CHECK_INT(7, peeking_iterator_next(it));
    CHECK(!peeking_iterator_has_next(it));
    peeking_iterator_free(it);
    it = over(&none);
    CHECK(!peeking_iterator_has_next(it));
    peeking_iterator_free(it);
}
//// sub
Wrap an `Iterator<Integer>` in a => Wrap an iterator over numbers in a
* `PeekingIterator(Iterator<Integer> it)` => * creating it from another iterator
* `Integer next()`, `bool hasNext()`, `Integer peek()` => * `int next()`, `bool hasNext()`, `int peek()`
A separate flag, not `NULL`, records => A separate flag, not a special number, records
