//// h
/* A stack that returns the most frequent value first. Release it with freq_stack_free. */
typedef struct FreqStack FreqStack;

FreqStack *freq_stack_create(void);
void freq_stack_push(FreqStack *s, int val);
/* Removes and returns the most frequent value, the latest one if several. The stack must not be empty. */
int freq_stack_pop(FreqStack *s);
void freq_stack_free(FreqStack *s);
//// v1
struct FreqStack {
    HashMap count;
    Heap heap; /* the highest frequency on top, then the latest time */
    int time;
};

FreqStack *freq_stack_create(void) { return xcalloc(1, sizeof(FreqStack)); }

void freq_stack_push(FreqStack *s, int val) {
    heap_push(&s->heap, -++*map_at(&s->count, val), -s->time++, val);
}

int freq_stack_pop(FreqStack *s) {
    int val = (int)heap_pop(&s->heap).value;
    --*map_at(&s->count, val);
    return val;
}

void freq_stack_free(FreqStack *s) {
    map_free(&s->count);
    heap_free(&s->heap);
    free(s);
}
//// v2
struct FreqStack {
    HashMap count;
    Vec2 layers; /* layers.data[f - 1]: the values that came for the f-th time */
};

FreqStack *freq_stack_create(void) { return xcalloc(1, sizeof(FreqStack)); }

void freq_stack_push(FreqStack *s, int val) {
    int f = (int)++*map_at(&s->count, val);
    if (f > s->layers.len) vec2_push(&s->layers, (Vec){0});
    vec_push(&s->layers.data[f - 1], val);
}

int freq_stack_pop(FreqStack *s) {
    Vec *highest = &s->layers.data[s->layers.len - 1];
    int val = vec_pop(highest);
    if (highest->len == 0) {
        vec_free(highest);
        s->layers.len--;
    }
    --*map_at(&s->count, val);
    return val;
}

void freq_stack_free(FreqStack *s) {
    map_free(&s->count);
    vec2_free(&s->layers);
    free(s);
}
//// test
TEST(example) {
    FreqStack *s = freq_stack_create();
    int values[] = {5, 7, 5, 7, 4, 5};
    for (int i = 0; i < 6; i++) freq_stack_push(s, values[i]);
    CHECK_INT(5, freq_stack_pop(s));
    CHECK_INT(7, freq_stack_pop(s));
    CHECK_INT(5, freq_stack_pop(s));
    CHECK_INT(4, freq_stack_pop(s));
    freq_stack_push(s, 7);
    CHECK_INT(7, freq_stack_pop(s));
    CHECK_INT(7, freq_stack_pop(s));
    CHECK_INT(5, freq_stack_pop(s));
    freq_stack_free(s);
}
