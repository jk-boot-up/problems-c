#include "maximum_twin_sum.h"

#include "list_node.h"
#include "util.h"
#include "vec.h"

int pair_sum(ListNode *head) {
    Vec values = {0};
    for (const ListNode *node = head; node; node = node->next) vec_push(&values, node->val);
    int best = 0;
    for (int i = 0, j = values.len - 1; i < j; i++, j--) best = imax(best, values.data[i] + values.data[j]);
    vec_free(&values);
    return best;
}
