//// h
/* Merges the k sorted lists by relinking their nodes and returns the head. The lists array itself may be changed. */
ListNode *merge_k_lists(ListNode **lists, int k);
//// v1
ListNode *merge_k_lists(ListNode **lists, int k) {
    Heap heap = {0}; /* the value of a list's head -> the index of the list */
    for (int i = 0; i < k; i++) {
        if (lists[i]) heap_push(&heap, lists[i]->val, i, i);
    }
    ListNode dummy = {0, NULL}, *tail = &dummy;
    while (heap.len > 0) {
        int i = (int)heap_pop(&heap).value;
        tail = tail->next = lists[i];
        lists[i] = lists[i]->next;
        if (lists[i]) heap_push(&heap, lists[i]->val, i, i);
    }
    heap_free(&heap);
    return dummy.next;
}
//// v2
static ListNode *merge(ListNode *a, ListNode *b) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    while (a && b) {
        ListNode **smaller = a->val <= b->val ? &a : &b;
        tail = tail->next = *smaller;
        *smaller = tail->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}

ListNode *merge_k_lists(ListNode **lists, int k) {
    if (k == 0) return NULL;
    for (int step = 1; step < k; step *= 2) {
        for (int i = 0; i + step < k; i += 2 * step) {
            lists[i] = merge(lists[i], lists[i + step]);
        }
    }
    return lists[0];
}
//// test
TEST(three) {
    ListNode *lists[] = {LIST(1, 4, 5), LIST(1, 3, 4), LIST(2, 6)};
    CHECK_LIST("[1,1,2,3,4,4,5,6]", merge_k_lists(lists, 3));
}

TEST(empty) {
    ListNode *lists[] = {NULL};
    CHECK(merge_k_lists(lists, 0) == NULL);
    CHECK(merge_k_lists(lists, 1) == NULL);
}

TEST(many) {
    ListNode *lists[7];
    for (int i = 0; i < 7; i++) lists[i] = LIST(i, i + 7, i + 14);
    CHECK_LIST("[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20]", merge_k_lists(lists, 7));
}
