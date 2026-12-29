#include "prune_tree.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[1,null,0,null,1]", prune_tree(TREE(1, NIL, 0, 0, 1)));
    CHECK_TREE("[1,null,1,null,1]", prune_tree(TREE(1, 0, 1, 0, 0, 0, 1)));
    CHECK_TREE("[1,1,0,1,1,null,1]", prune_tree(TREE(1, 1, 0, 1, 1, 0, 1, 0)));
    CHECK(prune_tree(TREE(0, 0, 0)) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
