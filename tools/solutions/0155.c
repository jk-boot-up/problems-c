//// h
/* A stack of ints that knows its minimum. Only push and free may be called on an empty stack. */
typedef struct MinStack MinStack;

MinStack *min_stack_create(void);
void min_stack_push(MinStack *s, int val);
void min_stack_pop(MinStack *s);
int min_stack_top(const MinStack *s);
int min_stack_get_min(const MinStack *s);
void min_stack_free(MinStack *s);
//// v1
struct MinStack {
    Vec values;
};

MinStack *min_stack_create(void) { return xcalloc(1, sizeof(MinStack)); }

void min_stack_push(MinStack *s, int val) { vec_push(&s->values, val); }

void min_stack_pop(MinStack *s) { vec_pop(&s->values); }

int min_stack_top(const MinStack *s) { return vec_top(&s->values); }

int min_stack_get_min(const MinStack *s) {
    int min = s->values.data[0];
    for (int i = 1; i < s->values.len; i++) min = imin(min, s->values.data[i]);
    return min;
}

void min_stack_free(MinStack *s) {
    vec_free(&s->values);
    free(s);
}
//// v2
struct MinStack {
    Vec values;
    Vec mins; /* mins.data[i] is the minimum of values.data[0..i] */
};

MinStack *min_stack_create(void) { return xcalloc(1, sizeof(MinStack)); }

void min_stack_push(MinStack *s, int val) {
    int min = s->values.len == 0 ? val : imin(val, vec_top(&s->mins));
    vec_push(&s->values, val);
    vec_push(&s->mins, min);
}

void min_stack_pop(MinStack *s) {
    vec_pop(&s->values);
    vec_pop(&s->mins);
}

int min_stack_top(const MinStack *s) { return vec_top(&s->values); }

int min_stack_get_min(const MinStack *s) { return vec_top(&s->mins); }

void min_stack_free(MinStack *s) {
    vec_free(&s->values);
    vec_free(&s->mins);
    free(s);
}
//// test
TEST(example) {
    MinStack *s = min_stack_create();
    min_stack_push(s, -2);
    min_stack_push(s, 0);
    min_stack_push(s, -3);
    CHECK_INT(-3, min_stack_get_min(s));
    min_stack_pop(s);
    CHECK_INT(0, min_stack_top(s));
    CHECK_INT(-2, min_stack_get_min(s));
    min_stack_free(s);
}

TEST(duplicates_of_minimum) {
    MinStack *s = min_stack_create();
    min_stack_push(s, 1);
    min_stack_push(s, 1);
    min_stack_pop(s);
    CHECK_INT(1, min_stack_get_min(s));
    min_stack_free(s);
}
