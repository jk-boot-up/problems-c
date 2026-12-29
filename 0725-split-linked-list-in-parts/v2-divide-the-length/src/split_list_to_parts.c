#include "split_list_to_parts.h"

#include <stdlib.h>

#include "list_node.h"

void split_list_to_parts(ListNode *head, int k, ListNode **out) {
    int n = list_length(head);
    ListNode *node = head;
    for (int i = 0; i < k; i++) {
        out[i] = node;
        if (!node) continue;
        int size = n / k + (i < n % k);
        for (int s = 1; s < size; s++) node = node->next;
        ListNode *next = node->next;
        node->next = NULL;
        node = next;
    }
}
