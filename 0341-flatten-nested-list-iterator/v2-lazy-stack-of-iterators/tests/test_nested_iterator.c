#include "nested_iterator.h"
#include "vec.h"
#include "test.h"

#define N(x) {.is_integer = true, .value = (x)}
#define ITEMS(...) (const NestedInteger[]){__VA_ARGS__}
#define L(...) {.items = ITEMS(__VA_ARGS__), .count = (int)(sizeof(ITEMS(__VA_ARGS__)) / sizeof(NestedInteger))}
#define EMPTY {.count = 0}

static Vec drain(const NestedInteger *items, int count) {
    NestedIterator *it = nested_iterator_create(items, count);
    Vec out = {0};
    while (nested_iterator_has_next(it)) vec_push(&out, nested_iterator_next(it));
    nested_iterator_free(it);
    return out;
}

TEST(examples) {
    NestedInteger one[] = {L(N(1), N(1)), N(2), L(N(1), N(1))};
    CHECK_VEC("[1,1,2,1,1]", drain(one, 3));
    NestedInteger two[] = {N(1), L(N(4), L(N(6)))};
    CHECK_VEC("[1,4,6]", drain(two, 2));
    NestedInteger three[] = {EMPTY, L(EMPTY)};
    CHECK_VEC("[]", drain(three, 2));
    NestedInteger four[] = {L(L(L(N(0)))), EMPTY, N(-3)};
    CHECK_VEC("[0,-3]", drain(four, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
