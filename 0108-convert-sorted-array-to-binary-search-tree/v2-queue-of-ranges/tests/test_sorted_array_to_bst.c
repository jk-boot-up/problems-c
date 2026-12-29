#include "sorted_array_to_bst.h"
#include "tree_node.h"
#include "test.h"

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

int main(void) {
    RUN(balanced_and_sorted);
    RUN(large);
    return test_failures != 0;
}
