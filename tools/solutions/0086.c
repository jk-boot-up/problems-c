//// h
/* Moves the nodes smaller than x before the others, keeping the order within both parts. Returns the head. */
ListNode *partition(ListNode *head, int x);
//// v1
ListNode *partition(ListNode *head, int x) {
    Vec values = {0};
    for (ListNode *node = head; node; node = node->next) {
        if (node->val < x) vec_push(&values, node->val);
    }
    for (ListNode *node = head; node; node = node->next) {
        if (node->val >= x) vec_push(&values, node->val);
    }
    int i = 0;
    for (ListNode *node = head; node; node = node->next) node->val = values.data[i++];
    vec_free(&values);
    return head;
}
//// v2
ListNode *partition(ListNode *head, int x) {
    ListNode less_head = {0, NULL}, rest_head = {0, NULL}, *less = &less_head, *rest = &rest_head;
    for (ListNode *n = head; n; n = n->next) {
        if (n->val < x) {
            less->next = n;
            less = n;
        } else {
            rest->next = n;
            rest = n;
        }
    }
    rest->next = NULL;
    less->next = rest_head.next;
    return less_head.next;
}
//// test
TEST(example1) {
    CHECK_LIST("[1,2,2,4,3,5]", partition(LIST(1, 4, 3, 2, 5, 2), 3));
}

TEST(two_nodes) {
    CHECK_LIST("[1,2]", partition(LIST(2, 1), 2));
}

TEST(empty) {
    CHECK(partition(NULL, 0) == NULL);
}
