#include "hand_of_straights.h"

#include <stdbool.h>

#include "heap.h"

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
