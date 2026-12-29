//// h
/* Removes and frees all nodes with the value val and returns the head of the rest. */
ListNode *remove_elements(ListNode *head, int val);
//// v1
ListNode *remove_elements(ListNode *head, int val) {
    if (!head) return NULL;
    head->next = remove_elements(head->next, val);
    if (head->val != val) return head;
    ListNode *rest = head->next;
    free(head);
    return rest;
}
//// v2
ListNode *remove_elements(ListNode *head, int val) {
    ListNode dummy = {0, head};
    for (ListNode *at = &dummy; at->next;) {
        ListNode *next = at->next;
        if (next->val == val) {
            at->next = next->next;
            free(next);
        } else {
            at = next;
        }
    }
    return dummy.next;
}
//// test
TEST(examples) {
    CHECK_LIST("[1,2,3,4,5]", remove_elements(LIST(1, 2, 6, 3, 4, 5, 6), 6));
    CHECK(remove_elements(NULL, 1) == NULL);
    CHECK(remove_elements(LIST(7, 7, 7, 7), 7) == NULL);
    CHECK_LIST("[2]", remove_elements(LIST(1, 2), 1));
}
