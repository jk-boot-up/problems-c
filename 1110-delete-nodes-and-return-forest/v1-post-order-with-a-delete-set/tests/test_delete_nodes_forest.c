#include "delete_nodes_forest.h"
#include "tree_node.h"
#include "test.h"

/* Checks and releases the tree with this root value. */
static void check_root(TreeNode **roots, int size, int val, const char *expected) {
    for (int i = 0; i < size; i++) {
        if (!roots[i] || roots[i]->val != val) continue;
        CHECK_TREE(expected, roots[i]);
        roots[i] = NULL;
        return;
    }
    CHECK(!"root found");
}

TEST(examples) {
    TreeNode *roots[7];
    CHECK_INT(3, del_nodes(TREE(1, 2, 3, 4, 5, 6, 7), INTS(3, 5), roots));
    check_root(roots, 3, 1, "[1,2,null,4]");
    check_root(roots, 3, 6, "[6]");
    check_root(roots, 3, 7, "[7]");
    CHECK_INT(1, del_nodes(TREE(1, 2, 4, NIL, 3), INTS(3), roots));
    check_root(roots, 1, 1, "[1,2,4]");
    CHECK_INT(2, del_nodes(TREE(1, 2, 3), INTS(1), roots));
    check_root(roots, 2, 2, "[2]");
    check_root(roots, 2, 3, "[3]");
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
