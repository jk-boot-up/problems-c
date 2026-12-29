#include "subtree_of_another_tree.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    TreeNode *a = TREE(3, 4, 5, 1, 2), *b = TREE(3, 4, 5, 1, 2, NIL, NIL, NIL, NIL, 0), *sub = TREE(4, 1, 2);
    CHECK(is_subtree(a, sub));
    CHECK(!is_subtree(b, sub));
    tree_free(a);
    tree_free(b);
    tree_free(sub);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
