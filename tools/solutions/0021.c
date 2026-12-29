//// h
/* Merges two sorted lists by relinking their nodes, and returns the new head. */
ListNode *merge_two_lists(ListNode *list1, ListNode *list2);
//// v1
ListNode *merge_two_lists(ListNode *list1, ListNode *list2) {
    if (!list1) return list2;
    if (!list2) return list1;
    if (list1->val <= list2->val) {
        list1->next = merge_two_lists(list1->next, list2);
        return list1;
    }
    list2->next = merge_two_lists(list1, list2->next);
    return list2;
}
//// v2
ListNode *merge_two_lists(ListNode *list1, ListNode *list2) {
    ListNode dummy = {0, NULL}, *tail = &dummy;
    while (list1 && list2) {
        if (list1->val <= list2->val) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }
    tail->next = list1 ? list1 : list2;
    return dummy.next;
}
//// test
TEST(interleaved) {
    CHECK_LIST("[1,1,2,3,4,4]", merge_two_lists(LIST(1, 2, 4), LIST(1, 3, 4)));
}

TEST(both_empty) {
    CHECK(merge_two_lists(NULL, NULL) == NULL);
}

TEST(one_empty) {
    CHECK_LIST("[0]", merge_two_lists(NULL, LIST(0)));
}
