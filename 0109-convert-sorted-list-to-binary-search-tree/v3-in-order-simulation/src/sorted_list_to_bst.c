#include "sorted_list_to_bst.h"

#include <stdlib.h>

#include "list_node.h"
#include "tree_node.h"

/* Builds a tree from the next size list nodes and moves cur behind them. */
static TreeNode *build(int size, const ListNode **cur) {
    if (size == 0) return NULL;
    TreeNode *left = build(size / 2, cur), *root = tree_node((*cur)->val, left, NULL);
    *cur = (*cur)->next;
    root->right = build(size - size / 2 - 1, cur);
    return root;
}

TreeNode *sorted_list_to_bst(const ListNode *head) {
    int n = 0;
    for (const ListNode *p = head; p; p = p->next) n++;
    return build(n, &head);
}
