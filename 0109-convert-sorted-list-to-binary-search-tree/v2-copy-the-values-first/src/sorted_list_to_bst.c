#include "sorted_list_to_bst.h"

#include <stdlib.h>

#include "list_node.h"
#include "tree_node.h"
#include "vec.h"

static TreeNode *build(const int *values, int from, int to) {
    if (from > to) return NULL;
    int middle = from + (to - from) / 2;
    return tree_node(values[middle], build(values, from, middle - 1), build(values, middle + 1, to));
}

TreeNode *sorted_list_to_bst(const ListNode *head) {
    Vec values = {0};
    for (; head; head = head->next) vec_push(&values, head->val);
    TreeNode *root = build(values.data, 0, values.len - 1);
    vec_free(&values);
    return root;
}
