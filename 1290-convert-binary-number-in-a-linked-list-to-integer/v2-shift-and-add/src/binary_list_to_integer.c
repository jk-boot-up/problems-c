#include "binary_list_to_integer.h"

#include "list_node.h"

int get_decimal_value(const ListNode *head) {
    int value = 0;
    for (; head; head = head->next) value = value << 1 | head->val;
    return value;
}
