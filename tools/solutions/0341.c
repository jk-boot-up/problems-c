//// h
/* Either a number, or a list of further items, which may be nested in the same way. */
typedef struct NestedInteger {
    bool is_integer;
    int value;                         /* if it is a number */
    const struct NestedInteger *items; /* if it is a list */
    int count;
} NestedInteger;

/* Returns all numbers of a nested list from left to right. Release it with nested_iterator_free. */
typedef struct NestedIterator NestedIterator;

/* The items must exist as long as the iterator. */
NestedIterator *nested_iterator_create(const NestedInteger *items, int count);
bool nested_iterator_has_next(NestedIterator *it);
/* May be called only while nested_iterator_has_next returns true. */
int nested_iterator_next(NestedIterator *it);
void nested_iterator_free(NestedIterator *it);
//// v1
struct NestedIterator {
    Vec flat;
    int position;
};

static void flatten(const NestedInteger *items, int count, Vec *flat) {
    for (int i = 0; i < count; i++) {
        if (items[i].is_integer) vec_push(flat, items[i].value);
        else flatten(items[i].items, items[i].count, flat);
    }
}

NestedIterator *nested_iterator_create(const NestedInteger *items, int count) {
    NestedIterator *it = xcalloc(1, sizeof *it);
    flatten(items, count, &it->flat);
    return it;
}

bool nested_iterator_has_next(NestedIterator *it) { return it->position < it->flat.len; }

int nested_iterator_next(NestedIterator *it) { return it->flat.data[it->position++]; }

void nested_iterator_free(NestedIterator *it) {
    vec_free(&it->flat);
    free(it);
}
//// v2
/* The part of a list that is still to be read. */
typedef struct {
    const NestedInteger *next, *end;
} Rest;

struct NestedIterator {
    Rest *stack;
    int size, capacity;
    const NestedInteger *ready; /* the next number, or NULL if it must still be searched */
};

static void push(NestedIterator *it, const NestedInteger *items, int count) {
    if (count == 0) return;
    if (it->size == it->capacity) {
        it->capacity = 2 * it->capacity + 4;
        it->stack = xrealloc(it->stack, (size_t)it->capacity * sizeof *it->stack);
    }
    it->stack[it->size++] = (Rest){items, items + count};
}

NestedIterator *nested_iterator_create(const NestedInteger *items, int count) {
    NestedIterator *it = xcalloc(1, sizeof *it);
    push(it, items, count);
    return it;
}

bool nested_iterator_has_next(NestedIterator *it) {
    while (!it->ready && it->size > 0) {
        Rest *top = &it->stack[it->size - 1];
        const NestedInteger *item = top->next++;
        if (top->next == top->end) it->size--;
        if (item->is_integer) it->ready = item;
        else push(it, item->items, item->count);
    }
    return it->ready != NULL;
}

int nested_iterator_next(NestedIterator *it) {
    nested_iterator_has_next(it); /* makes the next number ready */
    int value = it->ready->value;
    it->ready = NULL;
    return value;
}

void nested_iterator_free(NestedIterator *it) {
    free(it->stack);
    free(it);
}
//// test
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
//// sub
* `NestedIterator(List<NestedInteger> nestedList)` => * creating it from a nested list
`NestedInteger` (provided in this project) has `isInteger()`, `getInteger()` and `getList()`. => `NestedInteger` (provided in this project) is a struct that tells whether it is a number, and holds the number or the list.
into a plain list in the create function, then => into a plain list when the iterator is created, then
