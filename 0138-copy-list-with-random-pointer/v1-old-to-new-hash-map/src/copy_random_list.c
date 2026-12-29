#include "copy_random_list.h"

#include <stdlib.h>

#include "hash_map.h"

static Node *copy_of(const HashMap *copies, const Node *node) {
    return (Node *)(intptr_t)map_get(copies, (long long)(intptr_t)node, 0); /* NULL has no copy */
}

Node *copy_random_list(Node *head) {
    HashMap copies = {0}; /* address of a node -> address of its copy */
    for (Node *n = head; n; n = n->next) {
        Node *copy = malloc(sizeof *copy);
        copy->val = n->val;
        map_put(&copies, (long long)(intptr_t)n, (long long)(intptr_t)copy);
    }
    for (Node *n = head; n; n = n->next) {
        Node *copy = copy_of(&copies, n);
        copy->next = copy_of(&copies, n->next);
        copy->random = copy_of(&copies, n->random);
    }
    Node *result = copy_of(&copies, head);
    map_free(&copies);
    return result;
}
