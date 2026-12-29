#include "sum_root_to_leaf.h"

#include <stdlib.h>

#include "tree_node.h"
#include "util.h"
#include "vec.h"

static void collect(const TreeNode *node, const char *before, StrVec *numbers) {
    if (!node) return;
    StrBuf text = {0};
    sb_str(&text, before);
    sb_int(&text, node->val);
    if (!node->left && !node->right) strvec_push(numbers, copy_str(text.data));
    collect(node->left, text.data, numbers);
    collect(node->right, text.data, numbers);
    free(text.data);
}

int sum_numbers(const TreeNode *root) {
    StrVec numbers = {0};
    collect(root, "", &numbers);
    int sum = 0;
    for (int i = 0; i < numbers.len; i++) sum += atoi(numbers.data[i]);
    strvec_free(&numbers);
    return sum;
}
