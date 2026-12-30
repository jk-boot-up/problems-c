#include "reverse_linked_list_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"
#include "util.h"

ListNode *reverse_between(ListNode *head, int left, int right) {
    int n = list_length(head), k = 0;
    ListNode **nodes = xmalloc((size_t)n * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[k++] = node;
    for (int i = left - 1, j = right - 1; i < j; i++, j--) swap_int(&nodes[i]->val, &nodes[j]->val);
    free(nodes);
    return head;
}
