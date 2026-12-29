#include "maximum_split_product.h"
#include "tree_node.h"
#include "test.h"

static void check(int expected, TreeNode *root) {
    CHECK_INT(expected, max_product(root));
    tree_free(root);
}

TEST(examples) {
    check(110, TREE(1, 2, 3, 4, 5, 6));
    check(90, TREE(1, NIL, 2, 3, 4, NIL, NIL, 5, 6));
    check(1, TREE(1, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
