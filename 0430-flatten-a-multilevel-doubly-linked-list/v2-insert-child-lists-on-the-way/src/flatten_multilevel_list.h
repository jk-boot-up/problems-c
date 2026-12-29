#ifndef FLATTEN_MULTILEVEL_LIST_H
#define FLATTEN_MULTILEVEL_LIST_H

/* A node of a doubly linked list that can have another such list below it. */
typedef struct Node Node;
struct Node {
    int val;
    Node *prev, *next, *child;
};

/*
 * Puts every child list between its node and the next one, on all levels, and returns the head of the single list. No nodes
 * are created or freed.
 */
Node *flatten(Node *head);

#endif
