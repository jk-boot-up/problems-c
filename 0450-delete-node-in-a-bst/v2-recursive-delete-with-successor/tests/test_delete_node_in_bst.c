#include "delete_node_in_bst.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static void inorder(const TreeNode *n, Vec *out) {
    if (!n) return;
    inorder(n->left, out);
    vec_push(out, n->val);
    inorder(n->right, out);
}

static Vec after_delete(int key) {
    TreeNode *root = delete_node(TREE(5, 3, 6, 2, 4, NIL, 7), key);
    Vec out = {0};
    inorder(root, &out);
    tree_free(root);
    return out;
}

TEST(two_children) {
    CHECK_VEC("[2,4,5,6,7]", after_delete(3));
}

TEST(leaf_root_and_missing) {
    CHECK_VEC("[2,3,4,5,6]", after_delete(7));
    CHECK_VEC("[2,3,4,6,7]", after_delete(5));
    CHECK_VEC("[2,3,4,5,6,7]", after_delete(0));
}

int main(void) {
    RUN(two_children);
    RUN(leaf_root_and_missing);
    return test_failures != 0;
}
