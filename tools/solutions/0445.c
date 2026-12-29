//// h
/* The lists hold the digits of two numbers, the first digit in front. Returns their sum as a new list; the lists stay as they are. */
ListNode *add_two_numbers(ListNode *l1, ListNode *l2);
//// v1
ListNode *add_two_numbers(ListNode *l1, ListNode *l2) {
    Vec a = {0}, b = {0};
    for (const ListNode *n = l1; n; n = n->next) vec_push(&a, n->val);
    for (const ListNode *n = l2; n; n = n->next) vec_push(&b, n->val);
    ListNode *head = NULL;
    int carry = 0;
    while (a.len > 0 || b.len > 0 || carry > 0) {
        if (a.len > 0) carry += vec_pop(&a);
        if (b.len > 0) carry += vec_pop(&b);
        head = list_node(carry % 10, head);
        carry /= 10;
    }
    vec_free(&a);
    vec_free(&b);
    return head;
}
//// v2
static ListNode *reverse(ListNode *node) {
    ListNode *before = NULL;
    while (node) {
        ListNode *next = node->next;
        node->next = before;
        before = node;
        node = next;
    }
    return before;
}

ListNode *add_two_numbers(ListNode *l1, ListNode *l2) {
    ListNode *last1 = reverse(l1), *last2 = reverse(l2), *result = NULL;
    int carry = 0;
    for (const ListNode *a = last1, *b = last2; a || b || carry > 0;) {
        if (a) {
            carry += a->val;
            a = a->next;
        }
        if (b) {
            carry += b->val;
            b = b->next;
        }
        result = list_node(carry % 10, result);
        carry /= 10;
    }
    reverse(last1); /* put the lists back */
    reverse(last2);
    return result;
}
//// test
static ListNode *add(ListNode *a, ListNode *b) {
    ListNode *sum = add_two_numbers(a, b);
    list_free(a);
    list_free(b);
    return sum;
}

TEST(examples) {
    CHECK_LIST("[7,8,0,7]", add(LIST(7, 2, 4, 3), LIST(5, 6, 4)));
    CHECK_LIST("[8,0,7]", add(LIST(2, 4, 3), LIST(5, 6, 4)));
    CHECK_LIST("[0]", add(LIST(0), LIST(0)));
    CHECK_LIST("[1,0]", add(LIST(5), LIST(5)));
    CHECK_LIST("[1,0,0,0]", add(LIST(9, 9, 9), LIST(1)));
}
