//// h
/* Unlinks and frees the n-th node from the end, and returns the head. */
ListNode *remove_nth_from_end(ListNode *head, int n);
//// v1
ListNode *remove_nth_from_end(ListNode *head, int n) {
    int length = 0;
    for (ListNode *p = head; p; p = p->next) length++;
    ListNode dummy = {0, head}, *prev = &dummy;
    for (int i = 0; i < length - n; i++) prev = prev->next;
    ListNode *target = prev->next;
    prev->next = target->next;
    free(target);
    return dummy.next;
}
//// v2
ListNode *remove_nth_from_end(ListNode *head, int n) {
    ListNode dummy = {0, head}, *fast = &dummy, *slow = &dummy;
    for (int i = 0; i <= n; i++) fast = fast->next;
    while (fast) {
        fast = fast->next;
        slow = slow->next;
    }
    ListNode *target = slow->next;
    slow->next = target->next;
    free(target);
    return dummy.next;
}
//// test
TEST(middle) {
    CHECK_LIST("[1,2,3,5]", remove_nth_from_end(LIST(1, 2, 3, 4, 5), 2));
}

TEST(only_node) {
    CHECK(remove_nth_from_end(LIST(1), 1) == NULL);
}

TEST(head) {
    CHECK_LIST("[2]", remove_nth_from_end(LIST(1, 2), 2));
}
