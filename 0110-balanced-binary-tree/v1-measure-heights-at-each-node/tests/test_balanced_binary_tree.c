#include "balanced_binary_tree.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    TreeNode *a = TREE(3, 9, 20, NIL, NIL, 15, 7), *b = TREE(1, 2, 2, 3, 3, NIL, NIL, 4, 4);
    CHECK(is_balanced(a));
    CHECK(!is_balanced(b));
    CHECK(is_balanced(NULL));
    tree_free(a);
    tree_free(b);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
