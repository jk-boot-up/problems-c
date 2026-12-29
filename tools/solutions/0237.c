//// h
/* Removes the value of this node from its list. The node is not the last one; one node of the list is released. */
void delete_node(ListNode *node);
//// v1
void delete_node(ListNode *node) {
    while (true) {
        node->val = node->next->val;
        if (!node->next->next) break;
        node = node->next;
    }
    free(node->next);
    node->next = NULL;
}
//// v2
void delete_node(ListNode *node) {
    ListNode *gone = node->next;
    *node = *gone;
    free(gone);
}
//// test
TEST(examples) {
    ListNode *head = LIST(4, 5, 1, 9), *other = LIST(4, 5, 1, 9), *pair = LIST(1, 2);
    delete_node(head->next);
    CHECK_LIST("[4,1,9]", head);
    delete_node(other->next->next);
    CHECK_LIST("[4,5,9]", other);
    delete_node(pair);
    CHECK_LIST("[2]", pair);
}
