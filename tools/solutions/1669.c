//// h
/*
 * Replaces the nodes a to b (counted from 0, a >= 1, b not the last one) of list1 by list2. Returns the new list. Both lists
 * are used up: the caller frees only the result.
 */
ListNode *merge_in_between(ListNode *list1, int a, int b, ListNode *list2);
//// v1
ListNode *merge_in_between(ListNode *list1, int a, int b, ListNode *list2) {
    Vec values = {0};
    int i = 0;
    for (const ListNode *n = list1; n; n = n->next, i++) {
        if (i == a) {
            for (const ListNode *m = list2; m; m = m->next) vec_push(&values, m->val);
        }
        if (i < a || i > b) vec_push(&values, n->val);
    }
    list_free(list1);
    list_free(list2);
    ListNode *head = NULL;
    while (values.len > 0) head = list_node(vec_pop(&values), head);
    vec_free(&values);
    return head;
}
//// v2
ListNode *merge_in_between(ListNode *list1, int a, int b, ListNode *list2) {
    ListNode *before = list1, *tail = list2;
    for (int i = 1; i < a; i++) before = before->next;
    ListNode *after = before->next;
    for (int i = a; i <= b; i++) { /* these nodes are not needed any more */
        ListNode *next = after->next;
        free(after);
        after = next;
    }
    before->next = list2;
    while (tail->next) tail = tail->next;
    tail->next = after;
    return list1;
}
//// test
TEST(examples) {
    CHECK_LIST("[10,1,13,1000000,1000001,1000002,5]",
               merge_in_between(LIST(10, 1, 13, 6, 9, 5), 3, 4, LIST(1000000, 1000001, 1000002)));
    CHECK_LIST("[0,1,70,71,72,6]", merge_in_between(LIST(0, 1, 2, 3, 4, 5, 6), 2, 5, LIST(70, 71, 72)));
    CHECK_LIST("[1,9,3]", merge_in_between(LIST(1, 2, 3), 1, 1, LIST(9)));
}
