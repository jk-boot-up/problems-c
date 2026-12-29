#include "palindrome_linked_list.h"

#include <stdbool.h>

#include "list_node.h"
#include "vec.h"

bool is_palindrome(ListNode *head) {
    Vec values = {0};
    for (ListNode *node = head; node; node = node->next) vec_push(&values, node->val);
    bool same = true;
    for (int i = 0, j = values.len - 1; i < j && same; i++, j--) same = values.data[i] == values.data[j];
    vec_free(&values);
    return same;
}
