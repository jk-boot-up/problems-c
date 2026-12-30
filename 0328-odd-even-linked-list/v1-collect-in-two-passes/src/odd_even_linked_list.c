#include "odd_even_linked_list.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"

ListNode *odd_even_list(ListNode *head) {
    int n = list_length(head), k = 0;
    ListNode **nodes = xmalloc((size_t)n * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[k++] = node;
    ListNode dummy = {0, NULL}, *tail = &dummy;
    for (int start = 0; start < 2; start++) {
        for (int i = start; i < n; i += 2) {
            tail = tail->next = nodes[i];
        }
    }
    tail->next = NULL;
    free(nodes);
    return dummy.next;
}
