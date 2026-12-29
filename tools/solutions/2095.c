//// h
/* Removes and frees the node at index length / 2 and returns the head. */
ListNode *delete_middle(ListNode *head);
//// v1
ListNode *delete_middle(ListNode *head) {
    int n = list_length(head);
    ListNode dummy = {0, head}, *before = &dummy;
    for (int i = 0; i < n / 2; i++) before = before->next;
    ListNode *middle = before->next;
    before->next = middle->next;
    free(middle);
    return dummy.next;
}
//// v2
ListNode *delete_middle(ListNode *head) {
    ListNode dummy = {0, head}, *slow = &dummy;
    for (const ListNode *fast = head; fast && fast->next; fast = fast->next->next) slow = slow->next;
    ListNode *middle = slow->next; /* slow stays one node behind the middle */
    slow->next = middle->next;
    free(middle);
    return dummy.next;
}
//// sub
so `n / 2 - 1` steps lead to its predecessor. A list with one node becomes empty. => so `n / 2` steps from a helper node in front of the head lead to its predecessor. A list with one node becomes empty.
//// test
TEST(examples) {
    CHECK_LIST("[1,3,4,1,2,6]", delete_middle(LIST(1, 3, 4, 7, 1, 2, 6)));
    CHECK_LIST("[1,2,4]", delete_middle(LIST(1, 2, 3, 4)));
    CHECK_LIST("[2]", delete_middle(LIST(2, 1)));
    CHECK(delete_middle(LIST(1)) == NULL);
}
