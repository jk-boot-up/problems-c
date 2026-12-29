#include "delete_leaves_with_value.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[1,null,3,null,4]", remove_leaf_nodes(TREE(1, 2, 3, 2, NIL, 2, 4), 2));
    CHECK_TREE("[1,3,null,null,2]", remove_leaf_nodes(TREE(1, 3, 3, 3, 2), 3));
    CHECK_TREE("[1]", remove_leaf_nodes(TREE(1, 2, NIL, 2, NIL, 2), 2));
    CHECK(remove_leaf_nodes(TREE(1, 1, 1), 1) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
