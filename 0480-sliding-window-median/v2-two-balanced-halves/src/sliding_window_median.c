#include "sliding_window_median.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

/* A heap of slots. Slot i % k holds number i, since number i - k has left the window by then. */
typedef struct {
    int *slots, len;
    const int *value; /* of each slot */
    int *place;       /* of each slot in its heap */
    bool largest_first;
} Half;

static bool comes_first(const Half *h, int a, int b) {
    return h->largest_first ? h->value[a] > h->value[b] : h->value[a] < h->value[b];
}

static void set(Half *h, int i, int slot) {
    h->slots[i] = slot;
    h->place[slot] = i;
}

/* Fills the hole at i with the slot, moving it up or down as far as needed. */
static void fill(Half *h, int i, int slot) {
    for (; i > 0 && comes_first(h, slot, h->slots[(i - 1) / 2]); i = (i - 1) / 2) set(h, i, h->slots[(i - 1) / 2]);
    for (int child; (child = 2 * i + 1) < h->len; i = child) {
        if (child + 1 < h->len && comes_first(h, h->slots[child + 1], h->slots[child])) child++;
        if (!comes_first(h, h->slots[child], slot)) break;
        set(h, i, h->slots[child]);
    }
    set(h, i, slot);
}

static void add(Half *h, int slot) {
    h->len++;
    fill(h, h->len - 1, slot);
}

/* Removes the slot at place i of the heap and returns it. */
static int take(Half *h, int i) {
    int slot = h->slots[i], last = h->slots[--h->len];
    if (i < h->len) fill(h, i, last);
    return slot;
}

void median_sliding_window(const int *nums, int n, int k, double *medians) {
    size_t size = ((size_t)k + 1) * sizeof(int);
    int *value = xmalloc(size), *place = xmalloc(size);
    Half low = {xmalloc(size), 0, value, place, true}, high = {xmalloc(size), 0, value, place, false};
    for (int i = 0; i < n; i++) {
        int slot = i % k;
        if (i >= k) {
            int at = place[slot];
            take(at < low.len && low.slots[at] == slot ? &low : &high, at);
        }
        value[slot] = nums[i];
        add(&low, slot);
        add(&high, take(&low, 0));
        while (low.len < high.len) add(&low, take(&high, 0));
        if (i < k - 1) continue;
        long long middle = value[low.slots[0]];
        medians[i - k + 1] = k % 2 == 1 ? (double)middle : (double)(middle + value[high.slots[0]]) / 2;
    }
    free(low.slots);
    free(high.slots);
    free(value);
    free(place);
}
