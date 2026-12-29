#include "search_in_bst.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    TreeNode *root = TREE(4, 2, 7, 1, 3);
    CHECK(search_bst(root, 2) == root->left);
    CHECK(search_bst(root, 3) == root->left->right);
    CHECK(search_bst(root, 5) == NULL);
    tree_free(root);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
