//// h
/* A stack of numbers. Release it with my_stack_free. */
typedef struct MyStack MyStack;

MyStack *my_stack_create(void);
void my_stack_push(MyStack *s, int x);
/* pop removes the newest number and top only returns it; the stack must not be empty. */
int my_stack_pop(MyStack *s);
int my_stack_top(const MyStack *s);
bool my_stack_empty(const MyStack *s);
void my_stack_free(MyStack *s);
//// v1
struct MyStack {
    Vec queue, helper; /* always emptied from the front in one go, so growable arrays will do */
    int top;
};

MyStack *my_stack_create(void) { return xcalloc(1, sizeof(MyStack)); }

void my_stack_push(MyStack *s, int x) {
    vec_push(&s->queue, x);
    s->top = x;
}

int my_stack_pop(MyStack *s) {
    int last = s->queue.data[s->queue.len - 1];
    for (int i = 0; i < s->queue.len - 1; i++) {
        s->top = s->queue.data[i];
        vec_push(&s->helper, s->top);
    }
    s->queue.len = 0;
    Vec t = s->queue; /* the queues change roles */
    s->queue = s->helper;
    s->helper = t;
    return last;
}

int my_stack_top(const MyStack *s) { return s->top; }

bool my_stack_empty(const MyStack *s) { return s->queue.len == 0; }

void my_stack_free(MyStack *s) {
    vec_free(&s->queue);
    vec_free(&s->helper);
    free(s);
}
//// v2
struct MyStack { /* a queue in a ring: after the last place comes place 0 */
    int *data;
    int cap, head, size;
};

MyStack *my_stack_create(void) { return xcalloc(1, sizeof(MyStack)); }

static int poll(MyStack *s) {
    int x = s->data[s->head];
    s->head = (s->head + 1) % s->cap;
    s->size--;
    return x;
}

static void add(MyStack *s, int x) {
    if (s->size == s->cap) {
        int cap = s->cap ? 2 * s->cap : 8, *data = xmalloc((size_t)cap * sizeof *data);
        for (int i = 0; i < s->size; i++) data[i] = s->data[(s->head + i) % s->cap];
        free(s->data);
        *s = (MyStack){data, cap, 0, s->size};
    }
    s->data[(s->head + s->size++) % s->cap] = x;
}

void my_stack_push(MyStack *s, int x) {
    add(s, x);
    for (int i = 1; i < s->size; i++) { /* bring the new number to the front */
        int first = poll(s);
        add(s, first);
    }
}

int my_stack_pop(MyStack *s) { return poll(s); }

int my_stack_top(const MyStack *s) { return s->data[s->head]; }

bool my_stack_empty(const MyStack *s) { return s->size == 0; }

void my_stack_free(MyStack *s) {
    free(s->data);
    free(s);
}
//// test
TEST(example) {
    MyStack *s = my_stack_create();
    my_stack_push(s, 1);
    my_stack_push(s, 2);
    CHECK_INT(2, my_stack_top(s));
    CHECK_INT(2, my_stack_pop(s));
    CHECK(!my_stack_empty(s));
    my_stack_push(s, 3);
    CHECK_INT(3, my_stack_pop(s));
    CHECK_INT(1, my_stack_pop(s));
    CHECK(my_stack_empty(s));
    my_stack_free(s);
}

TEST(many) {
    MyStack *s = my_stack_create();
    for (int i = 0; i < 50; i++) my_stack_push(s, i);
    for (int i = 49; i >= 0; i--) CHECK_INT(i, my_stack_pop(s));
    CHECK(my_stack_empty(s));
    my_stack_free(s);
}
