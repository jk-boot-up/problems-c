#include "peeking_iterator.h"
#include "test.h"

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

int main(void) {
    RUN(example);
    RUN(peek_first_and_empty);
    return test_failures != 0;
}
