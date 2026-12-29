#ifndef LINKED_LIST_RANDOM_NODE_H
#define LINKED_LIST_RANDOM_NODE_H

#include "list_node.h"

/* Picks random nodes of a list. Release it with random_node_free, which does not release the list. */
typedef struct RandomNode RandomNode;

/* The list has at least one node and must exist as long as the object. */
RandomNode *random_node_create(const ListNode *head);
/* Returns the value of a random node; all nodes are equally likely. Seed it with srand. */
int random_node_get(const RandomNode *r);
void random_node_free(RandomNode *r);

#endif
