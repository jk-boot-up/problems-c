#include "lowest_common_ancestor_bst.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    TreeNode *root = TREE(6, 2, 8, 0, 4, 7, 9, NIL, NIL, 3, 5);
    CHECK_INT(6, lowest_common_ancestor(root, tree_find(root, 2), tree_find(root, 8))->val);
    CHECK_INT(2, lowest_common_ancestor(root, tree_find(root, 2), tree_find(root, 4))->val);
    CHECK_INT(4, lowest_common_ancestor(root, tree_find(root, 3), tree_find(root, 5))->val);
    tree_free(root);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
