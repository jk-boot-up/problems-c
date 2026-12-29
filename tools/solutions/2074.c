//// h
/*
 * The nodes form groups with 1, 2, 3, ... nodes; the last group may be shorter. Reverses all groups with an even number of
 * nodes and returns the head.
 */
ListNode *reverse_even_length_groups(ListNode *head);
//// v1
ListNode *reverse_even_length_groups(ListNode *head) {
    Vec values = {0};
    for (const ListNode *n = head; n; n = n->next) vec_push(&values, n->val);
    for (int from = 0, size = 1; from < values.len; from += size++) {
        int to = imin(from + size, values.len);
        if ((to - from) % 2 != 0) continue;
        for (int i = from, j = to - 1; i < j; i++, j--) swap_int(&values.data[i], &values.data[j]);
    }
    int i = 0;
    for (ListNode *n = head; n; n = n->next) n->val = values.data[i++];
    vec_free(&values);
    return head;
}
//// v2
ListNode *reverse_even_length_groups(ListNode *head) {
    ListNode *end = head; /* the last node of the finished part */
    for (int size = 2; end->next; size++) {
        int count = 0;
        ListNode *last = end;
        for (; count < size && last->next; count++) last = last->next;
        if (count % 2 == 0) {
            ListNode *first = end->next;
            for (int k = 1; k < count; k++) { /* move the node behind first to the front */
                ListNode *moved = first->next;
                first->next = moved->next;
                moved->next = end->next;
                end->next = moved;
            }
            last = first;
        }
        end = last;
    }
    return head;
}
//// test
TEST(examples) {
    CHECK_LIST("[5,6,2,3,9,1,4,8,3,7]", reverse_even_length_groups(LIST(5, 2, 6, 3, 9, 1, 7, 3, 8, 4)));
    CHECK_LIST("[1,0,1,6]", reverse_even_length_groups(LIST(1, 1, 0, 6)));
    CHECK_LIST("[1,0,1,5,6]", reverse_even_length_groups(LIST(1, 1, 0, 6, 5)));
    CHECK_LIST("[2,1]", reverse_even_length_groups(LIST(2, 1)));
}
