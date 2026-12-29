//// h
/* Builds a search tree with the smallest possible height from a sorted list. The list stays as it is. */
TreeNode *sorted_list_to_bst(const ListNode *head);
//// v1
/* Uses the nodes in front of end. */
static TreeNode *build(const ListNode *from, const ListNode *end) {
    if (from == end) return NULL;
    const ListNode *slow = from, *fast = from;
    while (fast != end && fast->next != end) {
        slow = slow->next;
        fast = fast->next->next;
    }
    TreeNode *left = build(from, slow);
    return tree_node(slow->val, left, build(slow->next, end));
}

TreeNode *sorted_list_to_bst(const ListNode *head) {
    return build(head, NULL);
}
//// v2
static TreeNode *build(const int *values, int from, int to) {
    if (from > to) return NULL;
    int middle = from + (to - from) / 2;
    return tree_node(values[middle], build(values, from, middle - 1), build(values, middle + 1, to));
}

TreeNode *sorted_list_to_bst(const ListNode *head) {
    Vec values = {0};
    for (; head; head = head->next) vec_push(&values, head->val);
    TreeNode *root = build(values.data, 0, values.len - 1);
    vec_free(&values);
    return root;
}
//// v3
/* Builds a tree from the next size list nodes and moves cur behind them. */
static TreeNode *build(int size, const ListNode **cur) {
    if (size == 0) return NULL;
    TreeNode *left = build(size / 2, cur), *root = tree_node((*cur)->val, left, NULL);
    *cur = (*cur)->next;
    root->right = build(size - size / 2 - 1, cur);
    return root;
}

TreeNode *sorted_list_to_bst(const ListNode *head) {
    int n = 0;
    for (const ListNode *p = head; p; p = p->next) n++;
    return build(n, &head);
}
//// test
static int height(const TreeNode *n) { return n ? 1 + imax(height(n->left), height(n->right)) : 0; }

static void inorder(const TreeNode *n, Vec *out) {
    if (!n) return;
    inorder(n->left, out);
    vec_push(out, n->val);
    inorder(n->right, out);
}

TEST(balanced_and_sorted) {
    ListNode *list = LIST(-10, -3, 0, 5, 9);
    TreeNode *root = sorted_list_to_bst(list);
    Vec values = {0};
    inorder(root, &values);
    CHECK_VEC("[-10,-3,0,5,9]", values);
    CHECK_INT(3, height(root));
    CHECK(sorted_list_to_bst(NULL) == NULL);
    list_free(list);
    tree_free(root);
}
