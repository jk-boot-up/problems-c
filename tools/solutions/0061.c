//// h
/* Rotates the list to the right by k places and returns the new head. */
ListNode *rotate_right(ListNode *head, int k);
//// v1
ListNode *rotate_right(ListNode *head, int k) {
    if (!head || !head->next) return head;
    for (int round = k % list_length(head); round > 0; round--) {
        ListNode *before_last = head;
        while (before_last->next->next) before_last = before_last->next;
        ListNode *last = before_last->next;
        before_last->next = NULL;
        last->next = head;
        head = last;
    }
    return head;
}
//// v2
ListNode *rotate_right(ListNode *head, int k) {
    if (!head || !head->next) return head;
    int n = 1;
    ListNode *tail = head;
    while (tail->next) {
        tail = tail->next;
        n++;
    }
    tail->next = head; /* close the ring */
    ListNode *new_tail = head;
    for (int i = 0; i < n - k % n - 1; i++) new_tail = new_tail->next;
    ListNode *new_head = new_tail->next;
    new_tail->next = NULL;
    return new_head;
}
//// test
TEST(by_two) {
    CHECK_LIST("[4,5,1,2,3]", rotate_right(LIST(1, 2, 3, 4, 5), 2));
}

TEST(k_larger_than_length) {
    CHECK_LIST("[2,0,1]", rotate_right(LIST(0, 1, 2), 4));
}

TEST(empty) {
    CHECK(rotate_right(NULL, 3) == NULL);
}
