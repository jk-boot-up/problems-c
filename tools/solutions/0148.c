//// h
/* Sorts the list by relinking its nodes and returns the new head. */
ListNode *sort_list(ListNode *head);
//// v1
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

ListNode *sort_list(ListNode *head) {
    if (!head || !head->next) return head;
    ListNode *slow = head, *fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    ListNode *right = slow->next;
    slow->next = NULL;
    return merge(sort_list(head), sort_list(right));
}
//// v2
/* Cuts the list after size nodes and returns the head of the rest. */
static ListNode *split(ListNode *head, int size) {
    for (int i = 1; head && i < size; i++) head = head->next;
    if (!head) return NULL;
    ListNode *rest = head->next;
    head->next = NULL;
    return rest;
}

/* Merges a and b after tail and returns the new tail. */
static ListNode *merge(ListNode *a, ListNode *b, ListNode *tail) {
    while (a && b) {
        ListNode **smaller = a->val <= b->val ? &a : &b;
        tail = tail->next = *smaller;
        *smaller = tail->next;
    }
    tail->next = a ? a : b;
    while (tail->next) tail = tail->next;
    return tail;
}

ListNode *sort_list(ListNode *head) {
    int length = list_length(head);
    ListNode dummy = {0, head};
    for (int size = 1; size < length; size *= 2) {
        ListNode *tail = &dummy, *cur = dummy.next;
        while (cur) {
            ListNode *left = cur, *right = split(left, size);
            cur = split(right, size);
            tail = merge(left, right, tail);
        }
    }
    return dummy.next;
}
//// test
TEST(four) {
    CHECK_LIST("[1,2,3,4]", sort_list(LIST(4, 2, 1, 3)));
}

TEST(with_negatives) {
    CHECK_LIST("[-1,0,3,4,5]", sort_list(LIST(-1, 5, 3, 4, 0)));
}

TEST(empty) {
    CHECK(sort_list(NULL) == NULL);
}

TEST(random) {
    int values[1000];
    srand(7);
    for (int i = 0; i < 1000; i++) values[i] = rand() % 200 - 100;
    ListNode *head = sort_list(list_from(values, 1000)), *n = head;
    sort_ints(values, 1000);
    CHECK_INT(1000, list_length(head));
    for (int i = 0; i < 1000 && n; i++, n = n->next) CHECK_INT(values[i], n->val);
    list_free(head);
}
