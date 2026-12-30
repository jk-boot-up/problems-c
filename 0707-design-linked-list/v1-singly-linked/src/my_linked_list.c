#include "my_linked_list.h"

#include <stdlib.h>

#include "alloc.h"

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
