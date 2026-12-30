//// h
/* A stack with a limited size whose lowest values can be increased. Release it with custom_stack_free. */
typedef struct CustomStack CustomStack;

CustomStack *custom_stack_create(int max_size);
/* Does nothing if the stack is full. */
void custom_stack_push(CustomStack *s, int x);
/* Returns -1 if the stack is empty. */
int custom_stack_pop(CustomStack *s);
/* Adds val to the k lowest values, or to all if there are fewer. */
void custom_stack_increment(CustomStack *s, int k, int val);
void custom_stack_free(CustomStack *s);
//// v1
struct CustomStack {
    int max_size, size;
    int values[];
};

CustomStack *custom_stack_create(int max_size) {
    CustomStack *s = xmalloc(sizeof *s + (size_t)max_size * sizeof s->values[0]);
    s->max_size = max_size;
    s->size = 0;
    return s;
}

void custom_stack_push(CustomStack *s, int x) {
    if (s->size < s->max_size) s->values[s->size++] = x;
}

int custom_stack_pop(CustomStack *s) { return s->size == 0 ? -1 : s->values[--s->size]; }

void custom_stack_increment(CustomStack *s, int k, int val) {
    for (int i = 0; i < imin(k, s->size); i++) s->values[i] += val;
}

void custom_stack_free(CustomStack *s) { free(s); }
//// v2
typedef struct {
    int value;
    int add; /* still to be added to this value and to all below */
} Entry;

struct CustomStack {
    int max_size, size;
    Entry entries[];
};

CustomStack *custom_stack_create(int max_size) {
    CustomStack *s = xmalloc(sizeof *s + (size_t)max_size * sizeof s->entries[0]);
    s->max_size = max_size;
    s->size = 0;
    return s;
}

void custom_stack_push(CustomStack *s, int x) {
    if (s->size < s->max_size) s->entries[s->size++] = (Entry){x, 0};
}

int custom_stack_pop(CustomStack *s) {
    if (s->size == 0) return -1;
    Entry top = s->entries[--s->size];
    if (s->size > 0) s->entries[s->size - 1].add += top.add;
    return top.value + top.add;
}

void custom_stack_increment(CustomStack *s, int k, int val) {
    int top = imin(k, s->size) - 1;
    if (top >= 0) s->entries[top].add += val;
}

void custom_stack_free(CustomStack *s) { free(s); }
//// test
TEST(example) {
    CustomStack *s = custom_stack_create(3);
    custom_stack_push(s, 1);
    custom_stack_push(s, 2);
    CHECK_INT(2, custom_stack_pop(s));
    for (int x = 2; x <= 4; x++) custom_stack_push(s, x);
    custom_stack_increment(s, 5, 100);
    custom_stack_increment(s, 2, 100);
    CHECK_INT(103, custom_stack_pop(s));
    CHECK_INT(202, custom_stack_pop(s));
    CHECK_INT(201, custom_stack_pop(s));
    CHECK_INT(-1, custom_stack_pop(s));
    custom_stack_free(s);
}

TEST(increment_on_empty_and_reuse) {
    CustomStack *s = custom_stack_create(2);
    custom_stack_increment(s, 3, 5);
    custom_stack_push(s, 1);
    custom_stack_increment(s, 1, 10);
    CHECK_INT(11, custom_stack_pop(s));
    custom_stack_push(s, 7);
    CHECK_INT(7, custom_stack_pop(s));
    custom_stack_free(s);
}
