#include "largest_value_per_row.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static Vec values_and_free(TreeNode *root) {
    Vec result = largest_values(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_VEC("[1,3,9]", values_and_free(TREE(1, 3, 2, 5, 3, NIL, 9)));
    CHECK_VEC("[1,3]", values_and_free(TREE(1, 2, 3)));
    CHECK_VEC("[]", values_and_free(NULL));
    CHECK_VEC("[-2147483648]", values_and_free(tree_node(INT_MIN, NULL, NULL)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
