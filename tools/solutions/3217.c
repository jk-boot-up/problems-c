//// h
/* Removes and frees all nodes whose value is one of the m numbers. Returns the new head. */
ListNode *modified_list(const int *nums, int m, ListNode *head);
//// v1
ListNode *modified_list(const int *nums, int m, ListNode *head) {
    ListNode dummy = {.next = head};
    for (ListNode *node = &dummy; node->next;) {
        ListNode *next = node->next;
        bool found = false;
        for (int i = 0; i < m; i++) found |= nums[i] == next->val;
        if (!found) {
            node = next;
            continue;
        }
        node->next = next->next;
        free(next);
    }
    return dummy.next;
}
//// v2
ListNode *modified_list(const int *nums, int m, ListNode *head) {
    HashMap removed = {0};
    for (int i = 0; i < m; i++) map_add(&removed, nums[i]);
    ListNode dummy = {.next = head};
    for (ListNode *node = &dummy; node->next;) {
        ListNode *next = node->next;
        if (!map_has(&removed, next->val)) {
            node = next;
            continue;
        }
        node->next = next->next;
        free(next);
    }
    map_free(&removed);
    return dummy.next;
}
//// test
TEST(examples) {
    CHECK_LIST("[4,5]", modified_list(INTS(1, 2, 3), LIST(1, 2, 3, 4, 5)));
    CHECK_LIST("[2,2,2]", modified_list(INTS(1), LIST(1, 2, 1, 2, 1, 2)));
    CHECK_LIST("[1,2,3,4]", modified_list(INTS(5), LIST(1, 2, 3, 4)));
}
