//// h
/* Relinks the nodes: first those at places 1, 3, 5, ..., then the others. Returns the new head. */
ListNode *odd_even_list(ListNode *head);
//// v1
ListNode *odd_even_list(ListNode *head) {
    int n = list_length(head), k = 0;
    ListNode **nodes = xmalloc((size_t)n * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[k++] = node;
    ListNode dummy = {0, NULL}, *tail = &dummy;
    for (int start = 0; start < 2; start++) {
        for (int i = start; i < n; i += 2) {
            tail = tail->next = nodes[i];
        }
    }
    tail->next = NULL;
    free(nodes);
    return dummy.next;
}
//// v2
ListNode *odd_even_list(ListNode *head) {
    if (!head) return NULL;
    ListNode *odd = head, *even = head->next, *even_head = even;
    while (even && even->next) {
        odd->next = even->next;
        odd = odd->next;
        even->next = odd->next;
        even = even->next;
    }
    odd->next = even_head;
    return head;
}
//// test
TEST(examples) {
    CHECK_LIST("[1,3,5,2,4]", odd_even_list(LIST(1, 2, 3, 4, 5)));
    CHECK_LIST("[2,3,6,7,1,5,4]", odd_even_list(LIST(2, 1, 3, 5, 6, 4, 7)));
    CHECK(odd_even_list(NULL) == NULL);
}
