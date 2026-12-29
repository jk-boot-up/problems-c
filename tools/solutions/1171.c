//// h
/* Removes and frees neighbouring nodes with the sum 0 until there are none left, and returns the head of the rest. */
ListNode *remove_zero_sum_sublists(ListNode *head);
//// v1
/* Frees the nodes from first up to, but without, end. */
static void free_until(ListNode *first, const ListNode *end) {
    while (first != end) {
        ListNode *next = first->next;
        free(first);
        first = next;
    }
}

ListNode *remove_zero_sum_sublists(ListNode *head) {
    ListNode dummy = {0, head};
    for (ListNode *before = &dummy; before; before = before->next) {
        int sum = 0;
        for (ListNode *n = before->next, *next; n; n = next) {
            next = n->next;
            sum += n->val;
            if (sum != 0) continue;
            free_until(before->next, next);
            before->next = next;
        }
    }
    return dummy.next;
}
//// v2
/* Frees the nodes from first up to, but without, end. */
static void free_until(ListNode *first, const ListNode *end) {
    while (first != end) {
        ListNode *next = first->next;
        free(first);
        first = next;
    }
}

ListNode *remove_zero_sum_sublists(ListNode *head) {
    ListNode dummy = {0, head};
    HashMap last = {0}; /* prefix sum -> pointer to the last node with it */
    int sum = 0;
    for (ListNode *n = &dummy; n; n = n->next) {
        sum += n->val;
        map_put(&last, sum, (intptr_t)n);
    }
    sum = 0;
    for (ListNode *n = &dummy; n; n = n->next) {
        sum += n->val;
        ListNode *end = ((ListNode *)(intptr_t)map_get(&last, sum, 0))->next;
        free_until(n->next, end);
        n->next = end;
    }
    map_free(&last);
    return dummy.next;
}
//// test
TEST(examples) {
    CHECK_LIST("[3,1]", remove_zero_sum_sublists(LIST(1, 2, -3, 3, 1)));
    CHECK_LIST("[1,2,4]", remove_zero_sum_sublists(LIST(1, 2, 3, -3, 4)));
    CHECK_LIST("[1]", remove_zero_sum_sublists(LIST(1, 2, 3, -3, -2)));
    CHECK(remove_zero_sum_sublists(LIST(1, -1)) == NULL);
}
