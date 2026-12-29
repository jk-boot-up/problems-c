#include "minimum_depth.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    TreeNode *a = TREE(3, 9, 20, NIL, NIL, 15, 7), *b = TREE(2, NIL, 3, NIL, 4, NIL, 5, NIL, 6);
    CHECK_INT(2, min_depth(a));
    CHECK_INT(5, min_depth(b));
    CHECK_INT(0, min_depth(NULL));
    tree_free(a);
    tree_free(b);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
