//// h
/* Removes and frees the nodes with repeated values from a sorted list and returns its head. */
ListNode *delete_duplicates(ListNode *head);
//// v1
ListNode *delete_duplicates(ListNode *head) {
    if (!head || !head->next) return head;
    head->next = delete_duplicates(head->next);
    if (head->val != head->next->val) return head;
    ListNode *rest = head->next;
    free(head);
    return rest;
}
//// v2
ListNode *delete_duplicates(ListNode *head) {
    for (ListNode *at = head; at && at->next;) {
        ListNode *next = at->next;
        if (next->val == at->val) {
            at->next = next->next;
            free(next);
        } else {
            at = next;
        }
    }
    return head;
}
//// test
TEST(examples) {
    CHECK_LIST("[1,2]", delete_duplicates(LIST(1, 1, 2)));
    CHECK_LIST("[1,2,3]", delete_duplicates(LIST(1, 1, 2, 3, 3)));
    CHECK_LIST("[4]", delete_duplicates(LIST(4, 4, 4)));
    CHECK(delete_duplicates(NULL) == NULL);
}
