//// h
/* Reverses every full group of k nodes and returns the head; a shorter rest stays as it is. */
ListNode *reverse_k_group(ListNode *head, int k);
//// v1
ListNode *reverse_k_group(ListNode *head, int k) {
    int n = list_length(head), count = 0;
    if (n == 0) return NULL;
    ListNode **nodes = xmalloc((size_t)n * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[count++] = node;
    for (int start = 0; start + k <= n; start += k) {
        for (int i = start, j = start + k - 1; i < j; i++, j--) {
            ListNode *t = nodes[i];
            nodes[i] = nodes[j];
            nodes[j] = t;
        }
    }
    for (int i = 0; i < n; i++) nodes[i]->next = i + 1 < n ? nodes[i + 1] : NULL;
    head = nodes[0];
    free(nodes);
    return head;
}
//// v2
ListNode *reverse_k_group(ListNode *head, int k) {
    ListNode dummy = {0, head}, *group_prev = &dummy;
    while (true) {
        ListNode *kth = group_prev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;
        if (!kth) break;
        ListNode *group_next = kth->next, *prev = group_next, *cur = group_prev->next;
        while (cur != group_next) {
            ListNode *next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        ListNode *old_head = group_prev->next;
        group_prev->next = kth;
        group_prev = old_head;
    }
    return dummy.next;
}
//// test
TEST(pairs) {
    CHECK_LIST("[2,1,4,3,5]", reverse_k_group(LIST(1, 2, 3, 4, 5), 2));
}

TEST(triples) {
    CHECK_LIST("[3,2,1,4,5]", reverse_k_group(LIST(1, 2, 3, 4, 5), 3));
}

TEST(k_one) {
    CHECK_LIST("[1,2]", reverse_k_group(LIST(1, 2), 1));
}
