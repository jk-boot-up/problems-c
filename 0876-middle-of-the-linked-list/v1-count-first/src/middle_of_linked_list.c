#include "middle_of_linked_list.h"

#include "list_node.h"

ListNode *middle_node(ListNode *head) {
    ListNode *middle = head;
    for (int i = list_length(head) / 2; i > 0; i--) middle = middle->next;
    return middle;
}
