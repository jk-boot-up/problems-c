#include "palindrome_linked_list.h"

#include <stdbool.h>
#include <stdlib.h>

#include "list_node.h"

static ListNode *reverse(ListNode *head) {
    ListNode *prev = NULL;
    while (head) {
        ListNode *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

bool is_palindrome(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *last = reverse(slow);
    bool same = true;
    for (ListNode *a = head, *b = last; b && same; a = a->next, b = b->next) same = a->val == b->val;
    reverse(last); /* put the second half back */
    return same;
}
