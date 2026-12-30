//// h
/* Reverses the part of the list from position left to position right (1-based) and returns the head. */
ListNode *reverse_between(ListNode *head, int left, int right);
//// v1
ListNode *reverse_between(ListNode *head, int left, int right) {
    int n = list_length(head), k = 0;
    ListNode **nodes = xmalloc((size_t)n * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[k++] = node;
    for (int i = left - 1, j = right - 1; i < j; i++, j--) swap_int(&nodes[i]->val, &nodes[j]->val);
    free(nodes);
    return head;
}
//// v2
ListNode *reverse_between(ListNode *head, int left, int right) {
    ListNode dummy = {0, head}, *prev = &dummy;
    for (int i = 1; i < left; i++) prev = prev->next;
    ListNode *cur = prev->next;
    for (int i = 0; i < right - left; i++) {
        ListNode *move = cur->next;
        cur->next = move->next;
        move->next = prev->next;
        prev->next = move;
    }
    return dummy.next;
}
//// test
TEST(middle) {
    CHECK_LIST("[1,4,3,2,5]", reverse_between(LIST(1, 2, 3, 4, 5), 2, 4));
}

TEST(single) {
    CHECK_LIST("[5]", reverse_between(LIST(5), 1, 1));
}

TEST(whole) {
    CHECK_LIST("[3,2,1]", reverse_between(LIST(1, 2, 3), 1, 3));
}
