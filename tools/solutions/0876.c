//// h
/* Returns the middle node of the list, the second one if there are two. It still belongs to the list. */
ListNode *middle_node(ListNode *head);
//// v1
ListNode *middle_node(ListNode *head) {
    ListNode *middle = head;
    for (int i = list_length(head) / 2; i > 0; i--) middle = middle->next;
    return middle;
}
//// v2
ListNode *middle_node(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}
//// test
/* Checks that the middle has this value and that this many nodes begin with it. */
static void check_middle(ListNode *head, int value, int length) {
    ListNode *middle = middle_node(head);
    CHECK_INT(value, middle->val);
    CHECK_INT(length, list_length(middle));
    list_free(head);
}

TEST(examples) {
    check_middle(LIST(1, 2, 3, 4, 5), 3, 3);
    check_middle(LIST(1, 2, 3, 4, 5, 6), 4, 3);
}
