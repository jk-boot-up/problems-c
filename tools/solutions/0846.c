//// h
/* Returns whether the cards can be split into groups of group_size consecutive numbers. */
bool is_n_straight_hand(const int *hand, int n, int group_size);
//// v1
/* Takes one card with this number out of the heap; returns false if there is none. */
static bool remove_card(Heap *cards, long long number) {
    int i = 0;
    while (i < cards->len && cards->data[i].key != number) i++;
    if (i == cards->len) return false;
    for (; i > 0; i = (i - 1) / 2) cards->data[i] = cards->data[(i - 1) / 2]; /* move the gap to the top */
    heap_pop(cards);
    return true;
}

bool is_n_straight_hand(const int *hand, int n, int group_size) {
    if (n % group_size != 0) return false;
    Heap cards = {0};
    for (int i = 0; i < n; i++) heap_push(&cards, hand[i], 0, 0);
    bool ok = true;
    while (cards.len > 0 && ok) {
        long long first = heap_pop(&cards).key;
        for (int i = 1; i < group_size && ok; i++) ok = remove_card(&cards, first + i);
    }
    heap_free(&cards);
    return ok;
}
//// v2
bool is_n_straight_hand(const int *hand, int n, int group_size) {
    if (n % group_size != 0) return false;
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, hand[i]);
    int *values = copy_ints(hand, n);
    sort_ints(values, n);
    bool ok = true;
    for (int i = 0; i < n && ok; i++) {
        long long c = map_get(&count, values[i], 0); /* so many groups begin with this value */
        if (c == 0) continue;
        for (int x = values[i]; x < values[i] + group_size && ok; x++) {
            long long have = map_get(&count, x, 0);
            ok = have >= c;
            map_put(&count, x, have - c);
        }
    }
    free(values);
    map_free(&count);
    return ok;
}
//// sub
The library heap finds the minimum quickly => The heap finds the minimum quickly
//// test
TEST(examples) {
    CHECK(is_n_straight_hand(INTS(1, 2, 3, 6, 2, 3, 4, 7, 8), 3));
    CHECK(!is_n_straight_hand(INTS(1, 2, 3, 4, 5), 4));
    CHECK(is_n_straight_hand(INTS(8, 10, 12), 1));
}
