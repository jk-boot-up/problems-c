//// h
/*
 * Cuts the list into k parts whose lengths differ by at most one, the longer ones first, and writes them to out; missing
 * parts are NULL.
 */
void split_list_to_parts(ListNode *head, int k, ListNode **out);
//// v1
void split_list_to_parts(ListNode *head, int k, ListNode **out) {
    int n = list_length(head);
    ListNode **nodes = xmalloc(((size_t)n + 1) * sizeof *nodes);
    for (int i = 0; i < n; i++, head = head->next) nodes[i] = head;
    for (int i = 0; i < k; i++) {
        int start = i * (n / k) + imin(i, n % k);
        out[i] = start < n ? nodes[start] : NULL;
        if (start > 0) nodes[start - 1]->next = NULL;
    }
    free(nodes);
}
//// v2
void split_list_to_parts(ListNode *head, int k, ListNode **out) {
    int n = list_length(head);
    ListNode *node = head;
    for (int i = 0; i < k; i++) {
        out[i] = node;
        if (!node) continue;
        int size = n / k + (i < n % k);
        for (int s = 1; s < size; s++) node = node->next;
        ListNode *next = node->next;
        node->next = NULL;
        node = next;
    }
}
//// test
TEST(examples) {
    ListNode *parts[5];
    split_list_to_parts(LIST(1, 2, 3), 5, parts);
    CHECK_LIST("[1]", parts[0]);
    CHECK_LIST("[2]", parts[1]);
    CHECK_LIST("[3]", parts[2]);
    CHECK(!parts[3] && !parts[4]);
    split_list_to_parts(LIST(1, 2, 3, 4, 5, 6, 7, 8, 9, 10), 3, parts);
    CHECK_LIST("[1,2,3,4]", parts[0]);
    CHECK_LIST("[5,6,7]", parts[1]);
    CHECK_LIST("[8,9,10]", parts[2]);
    split_list_to_parts(NULL, 2, parts);
    CHECK(!parts[0] && !parts[1]);
}
