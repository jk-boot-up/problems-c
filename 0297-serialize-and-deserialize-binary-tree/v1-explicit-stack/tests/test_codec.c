#include "codec.h"
#include "tree_node.h"
#include "test.h"

TEST(round_trip) {
    TreeNode *root = TREE(1, 2, 3, NIL, NIL, 4, 5);
    char *s = serialize(root);
    CHECK_STR("1,2,#,#,3,4,#,#,5,#,#", s);
    CHECK_TREE("[1,2,3,null,null,4,5]", deserialize(s));
    free(s);
    tree_free(root);
}

TEST(empty) {
    char *s = serialize(NULL);
    CHECK(deserialize(s) == NULL);
    free(s);
}

TEST(negatives) {
    TreeNode *root = TREE(-1, NIL, -2, -3);
    char *s = serialize(root);
    CHECK_TREE("[-1,null,-2,-3]", deserialize(s));
    free(s);
    tree_free(root);
}

int main(void) {
    RUN(round_trip);
    RUN(empty);
    RUN(negatives);
    return test_failures != 0;
}
