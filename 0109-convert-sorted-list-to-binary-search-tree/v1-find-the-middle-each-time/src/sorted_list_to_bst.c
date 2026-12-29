#include "sorted_list_to_bst.h"

#include <stdlib.h>

#include "list_node.h"
#include "tree_node.h"

/* Uses the nodes in front of end. */
static TreeNode *build(const ListNode *from, const ListNode *end) {
    if (from == end) return NULL;
    const ListNode *slow = from, *fast = from;
    while (fast != end && fast->next != end) {
        slow = slow->next;
        fast = fast->next->next;
    }
    TreeNode *left = build(from, slow);
    return tree_node(slow->val, left, build(slow->next, end));
}

TreeNode *sorted_list_to_bst(const ListNode *head) {
    return build(head, NULL);
}
