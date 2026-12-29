//// h
/* Swaps every two neighbouring nodes by relinking them and returns the new head. */
ListNode *swap_pairs(ListNode *head);
//// v1
ListNode *swap_pairs(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *second = head->next;
    head->next = swap_pairs(second->next);
    second->next = head;
    return second;
}
//// v2
ListNode *swap_pairs(ListNode *head) {
    ListNode dummy = {0, head}, *prev = &dummy;
    while (prev->next && prev->next->next) {
        ListNode *a = prev->next, *b = a->next;
        a->next = b->next;
        b->next = a;
        prev->next = b;
        prev = a;
    }
    return dummy.next;
}
//// test
TEST(examples) {
    CHECK_LIST("[2,1,4,3]", swap_pairs(LIST(1, 2, 3, 4)));
    CHECK_LIST("[2,1,3]", swap_pairs(LIST(1, 2, 3)));
    CHECK(swap_pairs(NULL) == NULL);
}
