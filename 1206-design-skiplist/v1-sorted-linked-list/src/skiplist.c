#include "skiplist.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

typedef struct Node {
    int val;
    struct Node *next;
} Node;

struct Skiplist {
    Node *first;
};

Skiplist *skiplist_create(void) { return xcalloc(1, sizeof(Skiplist)); }

/* Returns the link to the first node that is not smaller than num. */
static Node **link_to(const Skiplist *list, int num) {
    Node **link = (Node **)&list->first;
    while (*link && (*link)->val < num) link = &(*link)->next;
    return link;
}

bool skiplist_search(const Skiplist *list, int target) {
    const Node *node = *link_to(list, target);
    return node && node->val == target;
}

void skiplist_add(Skiplist *list, int num) {
    Node **link = link_to(list, num), *node = xmalloc(sizeof *node);
    *node = (Node){num, *link};
    *link = node;
}

bool skiplist_erase(Skiplist *list, int num) {
    Node **link = link_to(list, num), *node = *link;
    if (!node || node->val != num) return false;
    *link = node->next;
    free(node);
    return true;
}

void skiplist_free(Skiplist *list) {
    for (Node *n = list->first, *next; n; n = next) {
        next = n->next;
        free(n);
    }
    free(list);
}
