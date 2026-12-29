#include "recover_bst.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    TreeNode *a = TREE(1, 3, NIL, NIL, 2), *b = TREE(3, 1, 4, NIL, NIL, 2);
    recover_tree(a);
    CHECK_TREE("[3,1,null,null,2]", a);
    recover_tree(b);
    CHECK_TREE("[2,1,4,null,null,3]", b);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
