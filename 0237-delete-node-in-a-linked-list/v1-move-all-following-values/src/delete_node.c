#include "delete_node.h"

#include <stdbool.h>
#include <stdlib.h>

#include "list_node.h"

void delete_node(ListNode *node) {
    while (true) {
        node->val = node->next->val;
        if (!node->next->next) break;
        node = node->next;
    }
    free(node->next);
    node->next = NULL;
}
