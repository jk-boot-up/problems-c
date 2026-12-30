#include "flatten_multilevel_list.h"

#include <stdlib.h>

#include "alloc.h"

typedef struct {
    Node **data;
    int size, capacity;
} Stack;

static void push(Stack *s, Node *node) {
    if (!node) return;
    if (s->size == s->capacity) {
        s->capacity = 2 * s->capacity + 8;
        s->data = xrealloc(s->data, (size_t)s->capacity * sizeof(Node *));
    }
    s->data[s->size++] = node;
}

Node *flatten(Node *head) {
    Stack stack = {0};
    Node *last = NULL;
    push(&stack, head);
    while (stack.size > 0) {
        Node *node = stack.data[--stack.size];
        push(&stack, node->next);
        push(&stack, node->child);
        node->child = NULL;
        node->prev = last;
        if (last) last->next = node;
        last = node;
    }
    free(stack.data);
    return head;
}
