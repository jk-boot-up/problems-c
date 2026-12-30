#include "next_larger_nodes.h"

#include <stdlib.h>

#include "alloc.h"
#include "list_node.h"
#include "vec.h"

int *next_larger_nodes(const ListNode *head, int *size) {
    Vec values = {0}, waiting = {0}; /* waiting: indices of the nodes without an answer */
    for (const ListNode *node = head; node; node = node->next) vec_push(&values, node->val);
    int *answer = xcalloc((size_t)values.len + 1, sizeof *answer);
    for (int i = 0; i < values.len; i++) {
        while (waiting.len > 0 && values.data[vec_top(&waiting)] < values.data[i]) {
            answer[vec_pop(&waiting)] = values.data[i];
        }
        vec_push(&waiting, i);
    }
    *size = values.len;
    vec_free(&values);
    vec_free(&waiting);
    return answer;
}
