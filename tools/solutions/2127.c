//// h
/*
 * Each of the n people comes to a round table only beside the favorite person. Returns the largest number of people who can
 * be invited.
 */
int maximum_invitations(const int *favorite, int n);
//// v1
int maximum_invitations(const int *favorite, int n) {
    int *chain = xcalloc((size_t)n, sizeof *chain);    /* longest chain that ends at a person of a pair */
    int *seen_by = xcalloc((size_t)n, sizeof *seen_by); /* 1 + the last start that visited each person */
    int longest = 0, pairs = 0;
    for (int start = 0; start < n; start++) {
        int at = start, steps = 0;
        while (seen_by[at] != start + 1 && favorite[favorite[at]] != at) {
            seen_by[at] = start + 1;
            at = favorite[at];
            steps++;
        }
        if (favorite[favorite[at]] == at) chain[at] = imax(chain[at], steps + 1);
        else if (at == start) longest = imax(longest, steps);
    }
    for (int i = 0; i < n; i++) pairs += chain[i];
    free(chain);
    free(seen_by);
    return imax(longest, pairs);
}
//// v2
int maximum_invitations(const int *favorite, int n) {
    int *fans = xcalloc((size_t)n, sizeof *fans), *chain = xcalloc((size_t)n, sizeof *chain); /* longest chain up to a person */
    int *queue = xmalloc((size_t)n * sizeof *queue), tail = 0, longest = 0, pairs = 0;
    for (int i = 0; i < n; i++) fans[favorite[i]]++;
    for (int i = 0; i < n; i++) {
        if (fans[i] == 0) queue[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        int i = queue[head], f = favorite[i];
        fans[i] = -1; /* not on a cycle */
        chain[f] = imax(chain[f], chain[i] + 1);
        if (--fans[f] == 0) queue[tail++] = f;
    }
    for (int i = 0; i < n; i++) {
        int length = 0;
        for (int j = i; fans[j] > 0; j = favorite[j]) {
            fans[j] = -1;
            length++;
        }
        if (length == 2) pairs += 2 + chain[i] + chain[favorite[i]];
        else longest = imax(longest, length);
    }
    free(fans);
    free(chain);
    free(queue);
    return imax(longest, pairs);
}
//// test
TEST(examples) {
    CHECK_INT(3, maximum_invitations(INTS(2, 2, 1, 2)));
    CHECK_INT(3, maximum_invitations(INTS(1, 2, 0)));
    CHECK_INT(4, maximum_invitations(INTS(3, 0, 1, 4, 1)));
    CHECK_INT(6, maximum_invitations(INTS(1, 0, 0, 2, 1, 4, 7, 8, 9, 6, 7, 10, 8)));
    CHECK_INT(4, maximum_invitations(INTS(1, 0, 3, 2)));
}
