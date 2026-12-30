//// h
/* Relinks the nodes of the non-empty list in the order first, last, second, second last, ... */
void reorder_list(ListNode *head);
//// v1
void reorder_list(ListNode *head) {
    int i = 0, j = 0;
    ListNode **nodes = xmalloc((size_t)list_length(head) * sizeof *nodes);
    for (ListNode *node = head; node; node = node->next) nodes[j++] = node;
    j--;
    while (i < j) {
        nodes[i++]->next = nodes[j];
        if (i < j) nodes[j--]->next = nodes[i];
    }
    nodes[i]->next = NULL;
    free(nodes);
}
//// v2
void reorder_list(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast->next && fast->next->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *second = NULL, *cur = slow->next;
    slow->next = NULL;
    while (cur) { /* reverse the second half */
        ListNode *next = cur->next;
        cur->next = second;
        second = cur;
        cur = next;
    }
    for (ListNode *first = head; second;) {
        ListNode *n1 = first->next, *n2 = second->next;
        first->next = second;
        second->next = n1;
        first = n1;
        second = n2;
    }
}
//// test
static ListNode *reorder(ListNode *head) {
    reorder_list(head);
    return head;
}

TEST(examples) {
    CHECK_LIST("[1,4,2,3]", reorder(LIST(1, 2, 3, 4)));
    CHECK_LIST("[1,5,2,4,3]", reorder(LIST(1, 2, 3, 4, 5)));
    CHECK_LIST("[1]", reorder(LIST(1)));
}
