//// h
/* The list has an even length. Returns the largest sum of the i-th node and the i-th node from the end. */
int pair_sum(ListNode *head);
//// v1
int pair_sum(ListNode *head) {
    Vec values = {0};
    for (const ListNode *node = head; node; node = node->next) vec_push(&values, node->val);
    int best = 0;
    for (int i = 0, j = values.len - 1; i < j; i++, j--) best = imax(best, values.data[i] + values.data[j]);
    vec_free(&values);
    return best;
}
//// v2
static ListNode *reverse(ListNode *head) {
    ListNode *prev = NULL;
    while (head) {
        ListNode *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

int pair_sum(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *last = reverse(slow);
    int best = 0;
    for (const ListNode *a = head, *b = last; b; a = a->next, b = b->next) best = imax(best, a->val + b->val);
    reverse(last); /* put the second half back */
    return best;
}
//// test
static int twin_sum(ListNode *head) {
    int result = pair_sum(head);
    list_free(head);
    return result;
}

TEST(examples) {
    CHECK_INT(6, twin_sum(LIST(5, 4, 2, 1)));
    CHECK_INT(7, twin_sum(LIST(4, 2, 2, 3)));
    CHECK_INT(100001, twin_sum(LIST(1, 100000)));
}
