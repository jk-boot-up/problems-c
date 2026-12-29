#include "sorted_list_to_bst.h"
#include "list_node.h"
#include "tree_node.h"
#include "util.h"
#include "vec.h"
#include "test.h"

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

int main(void) {
    RUN(balanced_and_sorted);
    return test_failures != 0;
}
