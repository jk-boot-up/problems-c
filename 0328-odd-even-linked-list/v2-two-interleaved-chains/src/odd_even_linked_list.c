#include "odd_even_linked_list.h"

#include <stdlib.h>

#include "list_node.h"

ListNode *odd_even_list(ListNode *head) {
    if (!head) return NULL;
    ListNode *odd = head, *even = head->next, *even_head = even;
    while (even && even->next) {
        odd->next = even->next;
        odd = odd->next;
        even->next = odd->next;
        even = even->next;
    }
    odd->next = even_head;
    return head;
}
