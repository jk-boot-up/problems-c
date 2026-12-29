#include "add_two_numbers.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *add_two_numbers(const ListNode *l1, const ListNode *l2) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    int carry = 0;
    while (l1 || l2 || carry) {
        int sum = carry;
        if (l1) { sum += l1->val; l1 = l1->next; }
        if (l2) { sum += l2->val; l2 = l2->next; }
        tail->next = list_node(sum % 10, NULL);
        tail = tail->next;
        carry = sum / 10;
    }
    return dummy.next;
}
