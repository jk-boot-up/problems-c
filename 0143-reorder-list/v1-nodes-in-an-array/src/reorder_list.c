#include "reorder_list.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"

void reorder_list(ListNode *head) {
    int i = 0, j = 0;
    ListNode **nodes = xmalloc((size_t)list_length(head) * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[j++] = node;
    j--;
    while (i < j) {
        nodes[i++]->next = nodes[j];
        if (i < j) nodes[j--]->next = nodes[i];
    }
    nodes[i]->next = NULL;
    free(nodes);
}
