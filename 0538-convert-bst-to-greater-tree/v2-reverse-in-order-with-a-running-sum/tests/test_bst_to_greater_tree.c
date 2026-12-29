#include "bst_to_greater_tree.h"
#include "tree_node.h"
#include "test.h"

TEST(examples) {
    CHECK_TREE("[30,36,21,36,35,26,15,null,null,null,33,null,null,null,8]",
               convert_bst(TREE(4, 1, 6, 0, 2, 5, 7, NIL, NIL, NIL, 3, NIL, NIL, NIL, 8)));
    CHECK_TREE("[1,null,1]", convert_bst(TREE(0, NIL, 1)));
    CHECK(convert_bst(NULL) == NULL);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
