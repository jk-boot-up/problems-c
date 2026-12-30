//// h
/*
 * Returns for each node of the list the value of the first later node with a larger value, or 0, and stores the number of
 * nodes in size. The caller frees the array.
 */
int *next_larger_nodes(const ListNode *head, int *size);
//// v1
int *next_larger_nodes(const ListNode *head, int *size) {
    *size = list_length(head);
    int *answer = xcalloc((size_t)*size + 1, sizeof *answer), i = 0;
    for (const ListNode *a = head; a; a = a->next, i++) {
        const ListNode *b = a->next;
        while (b && b->val <= a->val) b = b->next;
        if (b) answer[i] = b->val;
    }
    return answer;
}
//// v2
int *next_larger_nodes(const ListNode *head, int *size) {
    Vec values = {0}, waiting = {0}; /* waiting: indices of the nodes without an answer */
    for (const ListNode *node = head; node; node = node->next) vec_push(&values, node->val);
    int *answer = xcalloc((size_t)values.len + 1, sizeof *answer);
    for (int i = 0; i < values.len; i++) {
        while (waiting.len > 0 && values.data[vec_top(&waiting)] < values.data[i]) {
            answer[vec_pop(&waiting)] = values.data[i];
        }
        vec_push(&waiting, i);
    }
    *size = values.len;
    vec_free(&values);
    vec_free(&waiting);
    return answer;
}
//// sub
Copy the list into an array list for access by index. => Copy the values into an array for access by index.
//// test
static int *run(ListNode *list, int expected) {
    int size, *answer = next_larger_nodes(list, &size);
    CHECK_INT(expected, size);
    list_free(list);
    return answer;
}

TEST(examples) {
    int *a = run(LIST(2, 1, 5), 3), *b = run(LIST(2, 7, 4, 3, 5), 5), *c = run(LIST(3, 3), 2);
    CHECK_ARR(a, 3, 5, 5, 0);
    CHECK_ARR(b, 5, 7, 0, 5, 5, 0);
    CHECK_ARR(c, 2, 0, 0);
    free(a);
    free(b);
    free(c);
}
