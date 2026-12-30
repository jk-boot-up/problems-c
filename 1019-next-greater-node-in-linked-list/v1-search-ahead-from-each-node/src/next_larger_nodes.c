#include "next_larger_nodes.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"

int *next_larger_nodes(const ListNode *head, int *size) {
    *size = list_length(head);
    int *answer = xcalloc((size_t)*size + 1, sizeof *answer), i = 0;
    for (const ListNode *a = head; a; a = a->next, i++) {
        const ListNode *b = a->next;
        while (b && b->val <= a->val) b = b->next;
        if (b) answer[i] = b->val;
    }
    return answer;
}
