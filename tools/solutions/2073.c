//// h
/*
 * Person i in a queue wants tickets[i] tickets, buys one per second and then goes to the end again. Returns after how many
 * seconds person k has all tickets.
 */
int time_required_to_buy(const int *tickets, int n, int k);
//// v1
int time_required_to_buy(const int *tickets, int n, int k) {
    int *left = copy_ints(tickets, n), *queue = xmalloc((size_t)n * sizeof *queue); /* a ring of at most n people */
    int head = 0, size = n, time = 0;
    for (int i = 0; i < n; i++) queue[i] = i;
    while (left[k] > 0) {
        int i = queue[head];
        head = (head + 1) % n;
        size--;
        time++;
        if (--left[i] > 0) queue[(head + size++) % n] = i;
    }
    free(left);
    free(queue);
    return time;
}
//// v2
int time_required_to_buy(const int *tickets, int n, int k) {
    int time = 0;
    for (int i = 0; i < n; i++) time += imin(tickets[i], i <= k ? tickets[k] : tickets[k] - 1);
    return time;
}
//// test
TEST(examples) {
    CHECK_INT(6, time_required_to_buy(INTS(2, 3, 2), 2));
    CHECK_INT(8, time_required_to_buy(INTS(5, 1, 1, 1), 0));
    CHECK_INT(1, time_required_to_buy(INTS(1, 9), 0));
}
