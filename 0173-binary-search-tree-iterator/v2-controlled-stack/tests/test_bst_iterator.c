#include "bst_iterator.h"
#include "tree_node.h"
#include "test.h"

TEST(example) {
    TreeNode *root = TREE(7, 3, 15, NIL, NIL, 9, 20);
    BSTIterator *it = bst_iterator_create(root);
    CHECK_INT(3, bst_iterator_next(it));
    CHECK_INT(7, bst_iterator_next(it));
    CHECK(bst_iterator_has_next(it));
    CHECK_INT(9, bst_iterator_next(it));
    CHECK_INT(15, bst_iterator_next(it));
    CHECK_INT(20, bst_iterator_next(it));
    CHECK(!bst_iterator_has_next(it));
    bst_iterator_free(it);
    tree_free(root);
}

TEST(single) {
    TreeNode *root = TREE(1);
    BSTIterator *it = bst_iterator_create(root);
    CHECK_INT(1, bst_iterator_next(it));
    CHECK(!bst_iterator_has_next(it));
    bst_iterator_free(it);
    tree_free(root);
}

int main(void) {
    RUN(example);
    RUN(single);
    return test_failures != 0;
}
