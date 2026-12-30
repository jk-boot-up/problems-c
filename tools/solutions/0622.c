//// h
/* A queue with room for a fixed number of values. Release it with my_circular_queue_free. */
typedef struct MyCircularQueue MyCircularQueue;

MyCircularQueue *my_circular_queue_create(int k);
/* Appends a value; returns false if the queue is full. */
bool my_circular_queue_enqueue(MyCircularQueue *q, int value);
/* Removes the first value; returns false if the queue is empty. */
bool my_circular_queue_dequeue(MyCircularQueue *q);
/* Return the first and the last value, or -1 if the queue is empty. */
int my_circular_queue_front(const MyCircularQueue *q);
int my_circular_queue_rear(const MyCircularQueue *q);
bool my_circular_queue_is_empty(const MyCircularQueue *q);
bool my_circular_queue_is_full(const MyCircularQueue *q);
void my_circular_queue_free(MyCircularQueue *q);
//// v1
typedef struct Node {
    int value;
    struct Node *next;
} Node;

struct MyCircularQueue {
    int capacity, size;
    Node *head, *tail;
};

MyCircularQueue *my_circular_queue_create(int k) {
    MyCircularQueue *q = xcalloc(1, sizeof *q);
    q->capacity = k;
    return q;
}

bool my_circular_queue_enqueue(MyCircularQueue *q, int value) {
    if (my_circular_queue_is_full(q)) return false;
    Node *node = xmalloc(sizeof *node);
    *node = (Node){value, NULL};
    if (q->size++ == 0) q->head = node;
    else q->tail->next = node;
    q->tail = node;
    return true;
}

bool my_circular_queue_dequeue(MyCircularQueue *q) {
    if (my_circular_queue_is_empty(q)) return false;
    Node *gone = q->head;
    q->head = gone->next;
    q->size--;
    free(gone);
    return true;
}

int my_circular_queue_front(const MyCircularQueue *q) { return q->size == 0 ? -1 : q->head->value; }

int my_circular_queue_rear(const MyCircularQueue *q) { return q->size == 0 ? -1 : q->tail->value; }

bool my_circular_queue_is_empty(const MyCircularQueue *q) { return q->size == 0; }

bool my_circular_queue_is_full(const MyCircularQueue *q) { return q->size == q->capacity; }

void my_circular_queue_free(MyCircularQueue *q) {
    while (my_circular_queue_dequeue(q)) {
    }
    free(q);
}
//// v2
struct MyCircularQueue {
    int capacity, head, size;
    int data[];
};

MyCircularQueue *my_circular_queue_create(int k) {
    MyCircularQueue *q = xmalloc(sizeof *q + (size_t)k * sizeof q->data[0]);
    q->capacity = k;
    q->head = q->size = 0;
    return q;
}

bool my_circular_queue_enqueue(MyCircularQueue *q, int value) {
    if (my_circular_queue_is_full(q)) return false;
    q->data[(q->head + q->size++) % q->capacity] = value;
    return true;
}

bool my_circular_queue_dequeue(MyCircularQueue *q) {
    if (my_circular_queue_is_empty(q)) return false;
    q->head = (q->head + 1) % q->capacity;
    q->size--;
    return true;
}

int my_circular_queue_front(const MyCircularQueue *q) { return q->size == 0 ? -1 : q->data[q->head]; }

int my_circular_queue_rear(const MyCircularQueue *q) {
    return q->size == 0 ? -1 : q->data[(q->head + q->size - 1) % q->capacity];
}

bool my_circular_queue_is_empty(const MyCircularQueue *q) { return q->size == 0; }

bool my_circular_queue_is_full(const MyCircularQueue *q) { return q->size == q->capacity; }

void my_circular_queue_free(MyCircularQueue *q) { free(q); }
//// test
TEST(example) {
    MyCircularQueue *q = my_circular_queue_create(3);
    for (int i = 1; i <= 3; i++) CHECK(my_circular_queue_enqueue(q, i));
    CHECK(!my_circular_queue_enqueue(q, 4));
    CHECK_INT(3, my_circular_queue_rear(q));
    CHECK(my_circular_queue_is_full(q));
    CHECK(my_circular_queue_dequeue(q));
    CHECK(my_circular_queue_enqueue(q, 4));
    CHECK_INT(4, my_circular_queue_rear(q));
    CHECK_INT(2, my_circular_queue_front(q));
    my_circular_queue_free(q);
}

TEST(empty_queue) {
    MyCircularQueue *q = my_circular_queue_create(1);
    CHECK(my_circular_queue_is_empty(q));
    CHECK_INT(-1, my_circular_queue_front(q));
    CHECK_INT(-1, my_circular_queue_rear(q));
    CHECK(!my_circular_queue_dequeue(q));
    CHECK(my_circular_queue_enqueue(q, 9));
    CHECK(my_circular_queue_is_full(q));
    CHECK(my_circular_queue_dequeue(q));
    CHECK(my_circular_queue_is_empty(q));
    my_circular_queue_free(q);
}
