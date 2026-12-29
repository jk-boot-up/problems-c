#include "duplicate_subtrees.h"
#include "tree_node.h"
#include "vec.h"
#include "test.h"

static void write_tree(const TreeNode *node, StrBuf *out) {
    if (!node) {
        sb_char(out, '.');
        return;
    }
    sb_int(out, node->val);
    write_tree(node->left, out);
    write_tree(node->right, out);
}

/* Returns the found subtrees as texts (value, left, right; a dot for no child) and frees the tree. */
static StrVec solve(TreeNode *root) {
    int count;
    const TreeNode **found = find_duplicate_subtrees(root, &count);
    StrVec texts = {0};
    for (int i = 0; i < count; i++) {
        StrBuf text = {0};
        write_tree(found[i], &text);
        strvec_push(&texts, sb_take(&text));
    }
    free(found);
    tree_free(root);
    return texts;
}

TEST(examples) {
    CHECK_STRVEC_ANY("[24...,4..]", solve(TREE(1, 2, 3, 4, NIL, 2, 4, NIL, NIL, 4)));
    CHECK_STRVEC_ANY("[1..]", solve(TREE(2, 1, 1)));
    CHECK_STRVEC_ANY("[23...,3..]", solve(TREE(2, 2, 2, 3, NIL, 3, NIL)));
    CHECK_STRVEC_ANY("[]", solve(TREE(1, 2, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
