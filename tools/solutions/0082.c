//// h
/* Unlinks and frees every node whose value occurs more than once in the sorted list. Returns the head. */
ListNode *delete_duplicates(ListNode *head);
//// v1
ListNode *delete_duplicates(ListNode *head) {
    HashMap count = {0};
    for (ListNode *node = head; node; node = node->next) ++*map_at(&count, node->val);
    ListNode dummy = {0, NULL}, *tail = &dummy;
    for (ListNode *node = head, *next; node; node = next) {
        next = node->next;
        if (map_get(&count, node->val, 0) > 1) {
            free(node);
        } else {
            tail->next = node;
            tail = node;
        }
    }
    tail->next = NULL;
    map_free(&count);
    return dummy.next;
}
//// v2
ListNode *delete_duplicates(ListNode *head) {
    ListNode dummy = {0, head}, *prev = &dummy, *cur = head;
    while (cur) {
        if (cur->next && cur->next->val == cur->val) {
            int dup = cur->val;
            while (cur && cur->val == dup) {
                ListNode *next = cur->next;
                free(cur);
                cur = next;
            }
            prev->next = cur;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    return dummy.next;
}
//// test
TEST(middle_runs) {
    CHECK_LIST("[1,2,5]", delete_duplicates(LIST(1, 2, 3, 3, 4, 4, 5)));
}

TEST(run_at_head) {
    CHECK_LIST("[2,3]", delete_duplicates(LIST(1, 1, 1, 2, 3)));
}

TEST(all_duplicates) {
    CHECK(delete_duplicates(LIST(1, 1)) == NULL);
}
