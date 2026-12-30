#include "my_linked_list.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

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
