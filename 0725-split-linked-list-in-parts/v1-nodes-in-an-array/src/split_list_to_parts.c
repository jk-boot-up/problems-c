#include "split_list_to_parts.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"
#include "util.h"

void split_list_to_parts(ListNode *head, int k, ListNode **out) {
    int n = list_length(head);
    ListNode **nodes = xmalloc(((size_t)n + 1) * sizeof *nodes);
    for (int i = 0; i < n; i++, head = head->next) nodes[i] = head;
    for (int i = 0; i < k; i++) {
        int start = i * (n / k) + imin(i, n % k);
        out[i] = start < n ? nodes[start] : NULL;
        if (start > 0) nodes[start - 1]->next = NULL;
    }
    free(nodes);
}
