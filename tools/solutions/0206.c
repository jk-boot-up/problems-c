//// h
/* Reverses the list by relinking its nodes and returns the new head. */
ListNode *reverse_list(ListNode *head);
//// v1
ListNode *reverse_list(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *new_head = reverse_list(head->next);
    head->next->next = head;
    head->next = NULL;
    return new_head;
}
//// v2
ListNode *reverse_list(ListNode *head) {
    ListNode *prev = NULL, *cur = head;
    while (cur) {
        ListNode *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}
//// test
TEST(five) {
    CHECK_LIST("[5,4,3,2,1]", reverse_list(LIST(1, 2, 3, 4, 5)));
}

TEST(empty_and_single) {
    CHECK(reverse_list(NULL) == NULL);
    CHECK_LIST("[1]", reverse_list(LIST(1)));
}
