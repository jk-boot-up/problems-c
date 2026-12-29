//// h
/* Returns whether the values read the same both ways. The list may be changed for a while, but it is restored. */
bool is_palindrome(ListNode *head);
//// v1
bool is_palindrome(ListNode *head) {
    Vec values = {0};
    for (ListNode *node = head; node; node = node->next) vec_push(&values, node->val);
    bool same = true;
    for (int i = 0, j = values.len - 1; i < j && same; i++, j--) same = values.data[i] == values.data[j];
    vec_free(&values);
    return same;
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

bool is_palindrome(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *last = reverse(slow);
    bool same = true;
    for (ListNode *a = head, *b = last; b && same; a = a->next, b = b->next) same = a->val == b->val;
    reverse(last); /* put the second half back */
    return same;
}
//// test
TEST(examples) {
    ListNode *even = LIST(1, 2, 2, 1), *two = LIST(1, 2), *odd = LIST(1, 2, 3, 2, 1);
    CHECK(is_palindrome(even));
    CHECK(!is_palindrome(two));
    CHECK(is_palindrome(odd));
    CHECK_LIST("[1,2,2,1]", even);
    CHECK_LIST("[1,2]", two);
    CHECK_LIST("[1,2,3,2,1]", odd);
}
