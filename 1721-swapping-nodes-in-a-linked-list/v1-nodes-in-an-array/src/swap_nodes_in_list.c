#include "swap_nodes_in_list.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"
#include "util.h"

ListNode *swap_nodes(ListNode *head, int k) {
    int n = 0;
    ListNode **nodes = xmalloc((size_t)list_length(head) * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[n++] = node;
    swap_int(&nodes[k - 1]->val, &nodes[n - k]->val);
    free(nodes);
    return head;
}
