//// h
/* Sorts the list in ascending order with insertion sort and returns the new head. */
ListNode *insertion_sort_list(ListNode *head);
//// v1
ListNode *insertion_sort_list(ListNode *head) {
    Vec values = {0};
    for (const ListNode *n = head; n; n = n->next) vec_push(&values, n->val);
    for (int i = 1; i < values.len; i++) {
        int x = values.data[i], j = i;
        for (; j > 0 && values.data[j - 1] > x; j--) values.data[j] = values.data[j - 1];
        values.data[j] = x;
    }
    int i = 0;
    for (ListNode *n = head; n; n = n->next) n->val = values.data[i++];
    vec_free(&values);
    return head;
}
//// v2
ListNode *insertion_sort_list(ListNode *head) {
    ListNode dummy = {0, NULL}, *before = &dummy; /* the sorted list follows dummy */
    for (ListNode *cur = head, *next; cur; cur = next) {
        next = cur->next;
        if (before == &dummy || before->val >= cur->val) before = &dummy; /* start again */
        while (before->next && before->next->val < cur->val) before = before->next;
        cur->next = before->next;
        before->next = cur;
    }
    return dummy.next;
}
//// test
TEST(examples) {
    CHECK_LIST("[1,2,3,4]", insertion_sort_list(LIST(4, 2, 1, 3)));
    CHECK_LIST("[-1,0,3,4,5]", insertion_sort_list(LIST(-1, 5, 3, 4, 0)));
    CHECK_LIST("[1,1,2,2]", insertion_sort_list(LIST(2, 1, 2, 1)));
}
