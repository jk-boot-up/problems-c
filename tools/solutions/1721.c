//// h
/* Exchanges the values of the k-th node from the front and the k-th node from the end. Returns the head. */
ListNode *swap_nodes(ListNode *head, int k);
//// v1
ListNode *swap_nodes(ListNode *head, int k) {
    int n = 0;
    ListNode **nodes = xmalloc((size_t)list_length(head) * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[n++] = node;
    swap_int(&nodes[k - 1]->val, &nodes[n - k]->val);
    free(nodes);
    return head;
}
//// v2
ListNode *swap_nodes(ListNode *head, int k) {
    ListNode *fast = head, *slow = head;
    for (int i = 1; i < k; i++) fast = fast->next;
    ListNode *first = fast;
    while (fast->next) {
        fast = fast->next;
        slow = slow->next;
    }
    swap_int(&first->val, &slow->val);
    return head;
}
//// test
TEST(examples) {
    CHECK_LIST("[1,4,3,2,5]", swap_nodes(LIST(1, 2, 3, 4, 5), 2));
    CHECK_LIST("[7,9,6,6,8,7,3,0,9,5]", swap_nodes(LIST(7, 9, 6, 6, 7, 8, 3, 0, 9, 5), 5));
    CHECK_LIST("[1]", swap_nodes(LIST(1), 1));
    CHECK_LIST("[2,1]", swap_nodes(LIST(1, 2), 1));
    CHECK_LIST("[1,2,3]", swap_nodes(LIST(1, 2, 3), 2));
}
