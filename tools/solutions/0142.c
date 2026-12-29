//// h
/* Returns the node where the cycle of the list begins, or NULL if it has none. */
ListNode *detect_cycle(ListNode *head);
//// v1
ListNode *detect_cycle(ListNode *head) {
    HashMap seen = {0}; /* the addresses of the nodes, used as a set */
    while (head && map_add(&seen, (long long)(intptr_t)head)) head = head->next;
    map_free(&seen);
    return head;
}
//// v2
ListNode *detect_cycle(ListNode *head) {
    ListNode *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) { /* the entrance is as far from here as from the head */
            while (head != slow) {
                head = head->next;
                slow = slow->next;
            }
            return head;
        }
    }
    return NULL;
}
//// test
TEST(cycle) {
    ListNode n[4] = {{3, &n[1]}, {2, &n[2]}, {0, &n[3]}, {-4, &n[1]}};
    CHECK(detect_cycle(n) == &n[1]);
    ListNode m[2] = {{1, &m[1]}, {2, &m[0]}};
    CHECK(detect_cycle(m) == &m[0]);
}

TEST(no_cycle) {
    ListNode *head = LIST(1, 2, 3);
    CHECK(detect_cycle(head) == NULL);
    list_free(head);
}
