//// h
/* Builds a height-balanced search tree from the sorted values. The caller frees it. */
TreeNode *sorted_array_to_bst(const int *nums, int n);
//// v1
TreeNode *sorted_array_to_bst(const int *nums, int n) {
    if (n == 0) return NULL;
    int mid = (n - 1) / 2;
    return tree_node(nums[mid], sorted_array_to_bst(nums, mid), sorted_array_to_bst(nums + mid + 1, n - mid - 1));
}
//// v2
typedef struct {
    TreeNode *node; /* the node that gets the middle of nums[from..to] */
    int from, to;
} Part;

TreeNode *sorted_array_to_bst(const int *nums, int n) {
    if (n == 0) return NULL;
    Part *queue = xmalloc((size_t)n * sizeof *queue);
    int head = 0, tail = 0;
    TreeNode *root = tree_node(0, NULL, NULL);
    queue[tail++] = (Part){root, 0, n - 1};
    while (head < tail) {
        Part part = queue[head++];
        int middle = part.from + (part.to - part.from) / 2;
        part.node->val = nums[middle];
        if (part.from < middle) {
            part.node->left = tree_node(0, NULL, NULL);
            queue[tail++] = (Part){part.node->left, part.from, middle - 1};
        }
        if (middle < part.to) {
            part.node->right = tree_node(0, NULL, NULL);
            queue[tail++] = (Part){part.node->right, middle + 1, part.to};
        }
    }
    free(queue);
    return root;
}
//// test
/* Height of a balanced tree, or -1 if it is not balanced. */
static int height(const TreeNode *n) {
    if (!n) return 0;
    int l = height(n->left), r = height(n->right);
    if (l < 0 || r < 0 || abs(l - r) > 1) return -1;
    return 1 + (l > r ? l : r);
}

static int inorder(const TreeNode *n, int *out, int k) {
    if (!n) return k;
    k = inorder(n->left, out, k);
    out[k++] = n->val;
    return inorder(n->right, out, k);
}

TEST(balanced_and_sorted) {
    TreeNode *root = sorted_array_to_bst(INTS(-10, -3, 0, 5, 9));
    int values[5];
    CHECK(height(root) > 0);
    CHECK_INT(5, tree_size(root));
    inorder(root, values, 0);
    CHECK_ARR(values, 5, -10, -3, 0, 5, 9);
    tree_free(root);
}

TEST(large) {
    int nums[1000];
    for (int i = 0; i < 1000; i++) nums[i] = i;
    TreeNode *root = sorted_array_to_bst(nums, 1000);
    CHECK_INT(10, height(root));
    tree_free(root);
}
