//// h
/* A linked list with access by index (from 0). Release it with my_linked_list_free. */
typedef struct MyLinkedList MyLinkedList;

MyLinkedList *my_linked_list_create(void);
/* Returns the value at the index, or -1 if there is none. */
int my_linked_list_get(const MyLinkedList *l, int index);
void my_linked_list_add_at_head(MyLinkedList *l, int val);
void my_linked_list_add_at_tail(MyLinkedList *l, int val);
/* Inserts val in front of the index; index == length appends, and a larger index changes nothing. */
void my_linked_list_add_at_index(MyLinkedList *l, int index, int val);
/* Deletes the node at the index if there is one. */
void my_linked_list_delete_at_index(MyLinkedList *l, int index);
void my_linked_list_free(MyLinkedList *l);
//// v1
typedef struct Node Node;
struct Node {
    int val;
    Node *next;
};

struct MyLinkedList {
    Node start; /* a sentinel in front of the head */
    int size;
};

MyLinkedList *my_linked_list_create(void) { return xcalloc(1, sizeof(MyLinkedList)); }

/* Returns the node in front of the index. */
static Node *before(MyLinkedList *l, int index) {
    Node *node = &l->start;
    while (index-- > 0) node = node->next;
    return node;
}

int my_linked_list_get(const MyLinkedList *l, int index) {
    if (index < 0 || index >= l->size) return -1;
    const Node *node = l->start.next;
    while (index-- > 0) node = node->next;
    return node->val;
}

void my_linked_list_add_at_index(MyLinkedList *l, int index, int val) {
    if (index > l->size) return;
    Node *b = before(l, index), *node = xmalloc(sizeof *node);
    *node = (Node){val, b->next};
    b->next = node;
    l->size++;
}

void my_linked_list_add_at_head(MyLinkedList *l, int val) { my_linked_list_add_at_index(l, 0, val); }

void my_linked_list_add_at_tail(MyLinkedList *l, int val) { my_linked_list_add_at_index(l, l->size, val); }

void my_linked_list_delete_at_index(MyLinkedList *l, int index) {
    if (index < 0 || index >= l->size) return;
    Node *b = before(l, index), *node = b->next;
    b->next = node->next;
    free(node);
    l->size--;
}

void my_linked_list_free(MyLinkedList *l) {
    while (l->size > 0) my_linked_list_delete_at_index(l, 0);
    free(l);
}
//// v2
typedef struct Node Node;
struct Node {
    int val;
    Node *prev, *next;
};

struct MyLinkedList {
    Node first, last; /* sentinels in front of the head and behind the tail */
    int size;
};

MyLinkedList *my_linked_list_create(void) {
    MyLinkedList *l = xcalloc(1, sizeof *l);
    l->first.next = &l->last;
    l->last.prev = &l->first;
    return l;
}

/* Returns the node at the index; for index == size, this is the last sentinel. */
static const Node *node_at(const MyLinkedList *l, int index) {
    const Node *node;
    if (index < l->size / 2) {
        node = l->first.next;
        while (index-- > 0) node = node->next;
    } else {
        node = &l->last;
        while (index++ < l->size) node = node->prev;
    }
    return node;
}

int my_linked_list_get(const MyLinkedList *l, int index) {
    return index < 0 || index >= l->size ? -1 : node_at(l, index)->val;
}

void my_linked_list_add_at_index(MyLinkedList *l, int index, int val) {
    if (index > l->size) return;
    Node *after = (Node *)node_at(l, imax(index, 0)), *node = xmalloc(sizeof *node);
    *node = (Node){val, after->prev, after};
    after->prev->next = node;
    after->prev = node;
    l->size++;
}

void my_linked_list_add_at_head(MyLinkedList *l, int val) { my_linked_list_add_at_index(l, 0, val); }

void my_linked_list_add_at_tail(MyLinkedList *l, int val) { my_linked_list_add_at_index(l, l->size, val); }

void my_linked_list_delete_at_index(MyLinkedList *l, int index) {
    if (index < 0 || index >= l->size) return;
    Node *node = (Node *)node_at(l, index);
    node->prev->next = node->next;
    node->next->prev = node->prev;
    free(node);
    l->size--;
}

void my_linked_list_free(MyLinkedList *l) {
    while (l->size > 0) my_linked_list_delete_at_index(l, 0);
    free(l);
}
//// test
TEST(examples) {
    MyLinkedList *l = my_linked_list_create();
    my_linked_list_add_at_head(l, 1);
    my_linked_list_add_at_tail(l, 3);
    my_linked_list_add_at_index(l, 1, 2);
    CHECK_INT(2, my_linked_list_get(l, 1));
    my_linked_list_delete_at_index(l, 1);
    CHECK_INT(3, my_linked_list_get(l, 1));
    CHECK_INT(-1, my_linked_list_get(l, 2));
    my_linked_list_add_at_index(l, 5, 9);
    CHECK_INT(-1, my_linked_list_get(l, 5));
    my_linked_list_add_at_index(l, 2, 7);
    CHECK_INT(7, my_linked_list_get(l, 2));
    my_linked_list_delete_at_index(l, 0);
    CHECK_INT(3, my_linked_list_get(l, 0));
    my_linked_list_delete_at_index(l, 3);
    CHECK_INT(7, my_linked_list_get(l, 1));
    my_linked_list_free(l);
}

TEST(matches_array) {
    MyLinkedList *l = my_linked_list_create();
    int values[600], size = 0;
    unsigned seed = 9;
    for (int step = 0; step < 600; step++) {
        seed = seed * 1103515245u + 12345u;
        int index = (int)(seed / 65536 % (unsigned)(size + 1));
        if (step % 3 == 2) {
            my_linked_list_delete_at_index(l, index);
            if (index < size) memmove(values + index, values + index + 1, (size_t)(--size - index) * sizeof *values);
        } else {
            my_linked_list_add_at_index(l, index, step);
            memmove(values + index + 1, values + index, (size_t)(size++ - index) * sizeof *values);
            values[index] = step;
        }
    }
    for (int i = 0; i < size; i++) CHECK_INT(values[i], my_linked_list_get(l, i));
    CHECK_INT(-1, my_linked_list_get(l, size));
    my_linked_list_free(l);
}
