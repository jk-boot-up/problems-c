//// h
/*
 * An inner node of the list (with at least 2 nodes) is critical if it is larger or smaller than both neighbours. Writes the
 * smallest and the largest distance between two critical nodes to out, or -1 and -1 if there are fewer than two.
 */
void nodes_between_critical_points(const ListNode *head, int out[2]);
//// v1
void nodes_between_critical_points(const ListNode *head, int out[2]) {
    Vec points = {0};
    int at = 1;
    for (const ListNode *a = head; a->next->next; a = a->next, at++) {
        int x = a->val, y = a->next->val, z = a->next->next->val;
        if ((y > x && y > z) || (y < x && y < z)) vec_push(&points, at);
    }
    out[0] = out[1] = -1;
    if (points.len > 1) {
        out[0] = INT_MAX;
        out[1] = points.data[points.len - 1] - points.data[0];
        for (int i = 1; i < points.len; i++) out[0] = imin(out[0], points.data[i] - points.data[i - 1]);
    }
    vec_free(&points);
}
//// v2
void nodes_between_critical_points(const ListNode *head, int out[2]) {
    int first = 0, last = 0, smallest = INT_MAX, before = head->val, at = 1;
    for (const ListNode *node = head->next; node->next; node = node->next, at++) {
        int x = node->val, after = node->next->val;
        if (x > imax(before, after) || x < imin(before, after)) {
            if (first == 0) first = at;
            else smallest = imin(smallest, at - last);
            last = at;
        }
        before = x;
    }
    out[0] = first == last ? -1 : smallest;
    out[1] = first == last ? -1 : last - first;
}
//// test
static void check(int smallest, int largest, ListNode *list) {
    int out[2];
    nodes_between_critical_points(list, out);
    CHECK_ARR(out, 2, smallest, largest);
    list_free(list);
}

TEST(examples) {
    check(-1, -1, LIST(3, 1));
    check(1, 3, LIST(5, 3, 1, 2, 5, 1, 2));
    check(3, 3, LIST(1, 3, 2, 2, 3, 2, 2, 2, 7));
    check(-1, -1, LIST(1, 3, 2));
}
