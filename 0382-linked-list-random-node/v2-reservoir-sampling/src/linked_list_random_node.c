#include "linked_list_random_node.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"

struct RandomNode {
    const ListNode *head;
};

RandomNode *random_node_create(const ListNode *head) {
    RandomNode *r = xmalloc(sizeof *r);
    r->head = head;
    return r;
}

int random_node_get(const RandomNode *r) {
    int pick = r->head->val, i = 1;
    for (const ListNode *n = r->head->next; n; n = n->next) {
        i++;
        if (rand() % i == 0) pick = n->val;
    }
    return pick;
}

void random_node_free(RandomNode *r) { free(r); }
