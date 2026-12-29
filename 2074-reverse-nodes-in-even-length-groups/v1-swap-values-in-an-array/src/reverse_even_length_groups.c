#include "reverse_even_length_groups.h"

#include "list_node.h"
#include "util.h"
#include "vec.h"

ListNode *reverse_even_length_groups(ListNode *head) {
    Vec values = {0};
    for (const ListNode *n = head; n; n = n->next) vec_push(&values, n->val);
    for (int from = 0, size = 1; from < values.len; from += size++) {
        int to = imin(from + size, values.len);
        if ((to - from) % 2 != 0) continue;
        for (int i = from, j = to - 1; i < j; i++, j--) swap_int(&values.data[i], &values.data[j]);
    }
    int i = 0;
    for (ListNode *n = head; n; n = n->next) n->val = values.data[i++];
    vec_free(&values);
    return head;
}
