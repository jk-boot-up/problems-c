#include "reverse_k_group.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"

ListNode *reverse_k_group(ListNode *head, int k) {
    int n = list_length(head), count = 0;
    if (n == 0) return NULL;
    ListNode **nodes = xmalloc((size_t)n * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[count++] = node;
    for (int start = 0; start + k <= n; start += k) {
        for (int i = start, j = start + k - 1; i < j; i++, j--) {
            ListNode *t = nodes[i];
            nodes[i] = nodes[j];
            nodes[j] = t;
        }
    }
    for (int i = 0; i < n; i++) nodes[i]->next = i + 1 < n ? nodes[i + 1] : NULL;
    head = nodes[0];
    free(nodes);
    return head;
}
