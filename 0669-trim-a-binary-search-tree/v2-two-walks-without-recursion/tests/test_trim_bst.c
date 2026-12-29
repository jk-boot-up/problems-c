#include "trim_bst.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[1,null,2]", trim_bst(TREE(1, 0, 2), 1, 2));
    CHECK_TREE("[3,2,null,1]", trim_bst(TREE(3, 0, 4, NIL, 2, NIL, NIL, 1), 1, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
