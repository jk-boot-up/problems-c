#include "house_robber_iii.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    TreeNode *a = TREE(3, 2, 3, NIL, 3, NIL, 1), *b = TREE(3, 4, 5, 1, 3, NIL, 1);
    CHECK_INT(7, rob(a));
    CHECK_INT(9, rob(b));
    tree_free(a);
    tree_free(b);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
