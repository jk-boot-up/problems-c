#include "tree_directions.h"
#include "tree_node.h"
#include "test.h"

static char *solve(TreeNode *root, int start, int dest) {
    char *way = get_directions(root, start, dest);
    tree_free(root);
    return way;
}

TEST(examples) {
    CHECK_STR_FREE("UURL", solve(TREE(5, 1, 2, 3, NIL, 6, 4), 3, 6));
    CHECK_STR_FREE("L", solve(TREE(2, 1), 2, 1));
    CHECK_STR_FREE("U", solve(TREE(2, 1), 1, 2));
    CHECK_STR_FREE("UR", solve(TREE(1, 2, 3), 2, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
