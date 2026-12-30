#include "linked_list_random_node.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"
#include "vec.h"

struct RandomNode {
    Vec values;
};

RandomNode *random_node_create(const ListNode *head) {
    RandomNode *r = xcalloc(1, sizeof *r);
    for (; head; head = head->next) vec_push(&r->values, head->val);
    return r;
}

int random_node_get(const RandomNode *r) { return r->values.data[rand() % r->values.len]; }

void random_node_free(RandomNode *r) {
    vec_free(&r->values);
    free(r);
}
