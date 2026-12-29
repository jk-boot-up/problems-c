//// h
/* Returns whether following the next pointers from head never ends. */
bool has_cycle(const ListNode *head);
//// v1
bool has_cycle(const ListNode *head) {
    HashMap seen = {0}; /* the addresses of the nodes, used as a set */
    while (head && map_add(&seen, (long long)(intptr_t)head)) head = head->next;
    map_free(&seen);
    return head != NULL;
}
//// v2
bool has_cycle(const ListNode *head) {
    const ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}
//// test
TEST(cycle) {
    ListNode nodes[4] = {{3, &nodes[1]}, {2, &nodes[2]}, {0, &nodes[3]}, {-4, &nodes[1]}};
    CHECK(has_cycle(nodes));
}

TEST(self_loop) {
    ListNode node = {1, &node};
    CHECK(has_cycle(&node));
}

TEST(no_cycle) {
    ListNode *head = LIST(1, 2);
    CHECK(!has_cycle(head));
    CHECK(!has_cycle(NULL));
    list_free(head);
}
