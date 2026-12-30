//// h
/*
 * The top card is shown and removed, the next one goes to the bottom, and so on. Writes to out the order of the deck in
 * which the cards are shown in ascending order.
 */
void deck_revealed_increasing(const int *deck, int n, int *out);
//// v1
void deck_revealed_increasing(const int *deck, int n, int *out) {
    int *sorted = copy_ints(deck, n), *queue = xmalloc((size_t)(2 * n) * sizeof *queue), head = 0, tail = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) queue[tail++] = i;
    for (int i = 0; i < n; i++) {
        out[queue[head++]] = sorted[i];
        if (head < tail) {
            queue[tail++] = queue[head];
            head++;
        }
    }
    free(sorted);
    free(queue);
}
//// v2
void deck_revealed_increasing(const int *deck, int n, int *out) {
    int *sorted = copy_ints(deck, n), *cards = xmalloc((size_t)(2 * n) * sizeof *cards);
    int head = 2 * n, tail = 2 * n; /* the cards lie from head to tail and grow to the front */
    sort_ints(sorted, n);
    for (int i = n - 1; i >= 0; i--) {
        if (head < tail) {
            int bottom = cards[--tail];
            cards[--head] = bottom;
        }
        cards[--head] = sorted[i];
    }
    memcpy(out, cards + head, (size_t)n * sizeof *out);
    free(sorted);
    free(cards);
}
//// test
TEST(examples) {
    int out[7];
    deck_revealed_increasing(INTS(17, 13, 11, 2, 3, 5, 7), out);
    CHECK_ARR(out, 7, 2, 13, 3, 11, 5, 17, 7);
    deck_revealed_increasing(INTS(1000, 1), out);
    CHECK_ARR(out, 2, 1, 1000);
    deck_revealed_increasing(INTS(4), out);
    CHECK_ARR(out, 1, 4);
}
