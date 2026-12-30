//// h
/* A queue of numbers. Release it with my_queue_free. */
typedef struct MyQueue MyQueue;

MyQueue *my_queue_create(void);
void my_queue_push(MyQueue *q, int x);
/* pop removes the oldest number and peek only returns it; the queue must not be empty. */
int my_queue_pop(MyQueue *q);
int my_queue_peek(MyQueue *q);
bool my_queue_empty(const MyQueue *q);
void my_queue_free(MyQueue *q);
//// v1
struct MyQueue {
    Vec stack;  /* the oldest number on top */
    Vec helper; /* only used during a push */
};

MyQueue *my_queue_create(void) { return xcalloc(1, sizeof(MyQueue)); }

void my_queue_push(MyQueue *q, int x) {
    while (q->stack.len > 0) vec_push(&q->helper, vec_pop(&q->stack));
    vec_push(&q->stack, x);
    while (q->helper.len > 0) vec_push(&q->stack, vec_pop(&q->helper));
}

int my_queue_pop(MyQueue *q) { return vec_pop(&q->stack); }

int my_queue_peek(MyQueue *q) { return vec_top(&q->stack); }

bool my_queue_empty(const MyQueue *q) { return q->stack.len == 0; }

void my_queue_free(MyQueue *q) {
    vec_free(&q->stack);
    vec_free(&q->helper);
    free(q);
}
//// v2
struct MyQueue {
    Vec in, out; /* two stacks: the newest number is on top of in, the oldest on top of out */
};

MyQueue *my_queue_create(void) { return xcalloc(1, sizeof(MyQueue)); }

void my_queue_push(MyQueue *q, int x) { vec_push(&q->in, x); }

int my_queue_peek(MyQueue *q) {
    if (q->out.len == 0) {
        while (q->in.len > 0) vec_push(&q->out, vec_pop(&q->in));
    }
    return vec_top(&q->out);
}

int my_queue_pop(MyQueue *q) {
    my_queue_peek(q);
    return vec_pop(&q->out);
}

bool my_queue_empty(const MyQueue *q) { return q->in.len == 0 && q->out.len == 0; }

void my_queue_free(MyQueue *q) {
    vec_free(&q->in);
    vec_free(&q->out);
    free(q);
}
//// test
TEST(example) {
    MyQueue *q = my_queue_create();
    my_queue_push(q, 1);
    my_queue_push(q, 2);
    CHECK_INT(1, my_queue_peek(q));
    CHECK_INT(1, my_queue_pop(q));
    CHECK(!my_queue_empty(q));
    my_queue_push(q, 3);
    CHECK_INT(2, my_queue_pop(q));
    CHECK_INT(3, my_queue_pop(q));
    CHECK(my_queue_empty(q));
    my_queue_free(q);
}
