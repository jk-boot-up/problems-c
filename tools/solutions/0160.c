//// h
/* Returns the first node that both lists share, or NULL. */
ListNode *get_intersection_node(ListNode *head_a, ListNode *head_b);
//// v1
ListNode *get_intersection_node(ListNode *head_a, ListNode *head_b) {
    HashMap seen = {0}; /* the addresses of the nodes of the first list, used as a set */
    for (ListNode *node = head_a; node; node = node->next) map_add(&seen, (long long)(intptr_t)node);
    ListNode *node = head_b;
    while (node && !map_has(&seen, (long long)(intptr_t)node)) node = node->next;
    map_free(&seen);
    return node;
}
//// v2
ListNode *get_intersection_node(ListNode *head_a, ListNode *head_b) {
    int extra = list_length(head_a) - list_length(head_b);
    for (; extra > 0; extra--) head_a = head_a->next;
    for (; extra < 0; extra++) head_b = head_b->next;
    while (head_a != head_b) {
        head_a = head_a->next;
        head_b = head_b->next;
    }
    return head_a;
}
//// v3
ListNode *get_intersection_node(ListNode *head_a, ListNode *head_b) {
    ListNode *p = head_a, *q = head_b;
    while (p != q) {
        p = p ? p->next : head_b;
        q = q ? q->next : head_a;
    }
    return p;
}
//// test
TEST(shared) {
    ListNode n[] = {{8, &n[1]}, {4, &n[2]}, {5, NULL}};
    ListNode a[] = {{4, &a[1]}, {1, &n[0]}};
    ListNode b[] = {{5, &b[1]}, {6, &b[2]}, {1, &n[0]}};
    CHECK(get_intersection_node(a, b) == &n[0]);
}

TEST(disjoint) {
    ListNode *a = LIST(2, 6, 4), *b = LIST(1, 5);
    CHECK(get_intersection_node(a, b) == NULL);
    list_free(a);
    list_free(b);
}
